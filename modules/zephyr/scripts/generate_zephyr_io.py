#!/usr/bin/env python3
# Copyright (c) 2026 KT Elektronik GmbH
# SPDX-License-Identifier: EPL-2.0

import argparse
import base64
import datetime
import hashlib
import os
import pickle
import re
import sys
from pathlib import Path
from xml.sax.saxutils import escape


def sorted_aliases(edt, prefix: str):
    pat = re.compile(rf"^{re.escape(prefix)}(\d*)$")
    out = []
    for node in edt.nodes:
        for name in getattr(node, "aliases", []):
            m = pat.match(name)
            if m:
                idx = int(m.group(1)) if m.group(1) else 0
                out.append((idx, name, node))
    out.sort(key=lambda x: (x[0], x[1]))
    return out


def extract_ios(edt):
    gpios, adcs, pwms, led_strips = [], [], [], []
    used = set()

    for idx, alias, node in sorted_aliases(edt, "led"):
        if alias != f"led{idx}":
            continue
        port = f"LED{idx}"
        used.add(port)
        lbl = node.props["label"].val if "label" in node.props else alias
        gpios.append({
            "port": port,
            "var": f"gpio_led_{idx}",
            "decl": (
                f"static const struct gpio_dt_spec gpio_led_{idx} = "
                f"GPIO_DT_SPEC_GET(DT_ALIAS({alias}), gpios);"
            ),
            "flags": "GPIO_OUTPUT",
            "comment": f"Digital Output ({lbl})",
        })

    for idx, alias, node in sorted_aliases(edt, "sw"):
        if alias != f"sw{idx}":
            continue
        port = f"SW{idx}"
        used.add(port)
        lbl = node.props["label"].val if "label" in node.props else alias
        gpios.append({
            "port": port,
            "var": f"gpio_sw_{idx}",
            "decl": (
                f"static const struct gpio_dt_spec gpio_sw_{idx} = "
                f"GPIO_DT_SPEC_GET(DT_ALIAS({alias}), gpios);"
            ),
            "flags": "GPIO_INPUT | GPIO_INT_EDGE_BOTH",
            "comment": f"Digital Input ({lbl})",
        })

    user = edt.get_node("/zephyr,user")
    if user is not None and "digital-gpios" in user.props:
        for idx, entry in enumerate(user.props["digital-gpios"].val):
            pin = entry.data.get("pin", idx)
            cand = f"D{pin}" if f"D{pin}" not in used else f"DIO{idx}"
            port = re.sub(r"[^A-Za-z0-9_]", "_", cand)
            used.add(port)
            gpios.append({
                "port": port,
                "var": f"gpio_user_{idx}",
                "decl": (
                    f"static const struct gpio_dt_spec gpio_user_{idx} = "
                    f"GPIO_DT_SPEC_GET_BY_IDX(DT_PATH(zephyr_user), digital_gpios, {idx});"
                ),
                "flags": "GPIO_INPUT | GPIO_OUTPUT",
                "comment": f"Digital I/O ({entry.controller.name} pin {pin})",
            })

    if user is not None and "io-channels" in user.props:
        for idx, entry in enumerate(user.props["io-channels"].val):
            ch = entry.data.get("input", idx)
            adcs.append({
                "port": f"ADC_CH_{idx}",
                "decl": f"ADC_DT_SPEC_GET_BY_IDX(DT_PATH(zephyr_user), {idx}),",
                "comment": f"Analog Input ({entry.controller.name} ch {ch})",
            })

    pwm_list = [x for x in sorted_aliases(edt, "pwm") if x[1] == f"pwm{x[0]}"]
    for idx, alias, node in pwm_list:
        port = "PWM" if len(pwm_list) == 1 else f"PWM{idx}"
        pwms.append({
            "port": port,
            "var": f"pwm_spec_{idx}",
            "decl": (
                f"static const struct pwm_dt_spec pwm_spec_{idx} = "
                f"PWM_DT_SPEC_GET(DT_ALIAS({alias}));"
            ),
            "comment": f"PWM Output ({alias} -> {node.name})",
        })

    strip_list = sorted_aliases(edt, "led-strip")
    for idx, alias, node in strip_list:
        c_alias = alias.replace("-", "_")
        chain_len = node.props["chain-length"].val if "chain-length" in node.props else 1
        port = "LED_STRIP" if len(strip_list) == 1 else f"LED_STRIP{idx}"
        led_strips.append({
            "port": port,
            "c_alias": c_alias,
            "chain_len": chain_len,
            "comment": f"RGB LED Strip Output (0x00RRGGBB, {alias} -> {node.name})",
        })

    return gpios, adcs, pwms, led_strips


def get_reproducible_date(edt_pickle_path: Path) -> str:
    source_date_epoch = os.environ.get("SOURCE_DATE_EPOCH")
    if source_date_epoch is not None:
        ts = int(source_date_epoch)
    else:
        ts = edt_pickle_path.stat().st_mtime
    return datetime.datetime.fromtimestamp(ts, tz=datetime.timezone.utc).date().isoformat()


def render_fbt(fb_name: str, desc: str, version_date: str, gpios, adcs, pwms, led_strips) -> str:
    ports = [x["port"] for x in gpios + adcs + pwms + led_strips]
    withs = ['\t\t\t\t<With Var="QI"/>']
    withs += [f'\t\t\t\t<With Var="{escape(p)}"/>' for p in ports]
    withs.append('\t\t\t\t<With Var="UpdateInterval"/>')

    vars_xml = [
        '\t\t\t<VarDeclaration Name="QI" Type="BOOL" '
        'Comment="Event Input Qualifier"/>'
    ]
    for item in gpios + adcs + pwms + led_strips:
        vars_xml.append(
            f'\t\t\t<VarDeclaration Name="{escape(item["port"])}" '
            f'Type="STRING" Comment="{escape(item["comment"])}"/>'
        )
    vars_xml.append(
        '\t\t\t<VarDeclaration Name="UpdateInterval" Type="TIME" '
        'Comment="Poll Interval for Analog Inputs" InitialValue="T#40ms"/>'
    )

    return (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        f'<FBType Name="{escape(fb_name)}" Comment="{escape(desc)}">\n'
        f'\t<Identification Standard="61499-2" Description="{escape(desc)}">\n'
        '\t</Identification>\n'
        f'\t<VersionInfo Version="1.0" Author="generate_zephyr_io.py" Date="{escape(version_date)}">\n'
        '\t</VersionInfo>\n'
        '\t<CompilerInfo packageName="eclipse4diac::io::zephyr">\n'
        '\t</CompilerInfo>\n'
        '\t<InterfaceList>\n'
        '\t\t<EventInputs>\n'
        '\t\t\t<Event Name="INIT" Type="Event" Comment="Service Initialization">\n'
        f'{chr(10).join(withs)}\n'
        '\t\t\t</Event>\n'
        '\t\t</EventInputs>\n'
        '\t\t<EventOutputs>\n'
        '\t\t\t<Event Name="INITO" Type="Event" Comment="Initialization Confirm">\n'
        '\t\t\t\t<With Var="QO"/>\n'
        '\t\t\t\t<With Var="STATUS"/>\n'
        '\t\t\t</Event>\n'
        '\t\t\t<Event Name="IND" Type="Event" Comment="Indication from Resource">\n'
        '\t\t\t\t<With Var="QO"/>\n'
        '\t\t\t\t<With Var="STATUS"/>\n'
        '\t\t\t</Event>\n'
        '\t\t</EventOutputs>\n'
        '\t\t<InputVars>\n'
        f'{chr(10).join(vars_xml)}\n'
        '\t\t</InputVars>\n'
        '\t\t<OutputVars>\n'
        '\t\t\t<VarDeclaration Name="QO" Type="BOOL" Comment="Event Output Qualifier"/>\n'
        '\t\t\t<VarDeclaration Name="STATUS" Type="STRING" Comment="Service Status"/>\n'
        '\t\t</OutputVars>\n'
        '\t</InterfaceList>\n'
        '</FBType>\n'
    )


def compute_fbt_type_hash(fbt_xml: str) -> str:
    """Compute Eclipse 4diac LibraryElementHasher v2:SHA3-512 hash from .fbt XML."""
    stripped = re.sub(
        r"\t<(?:Identification|VersionInfo)[\s\S]*?</(?:Identification|VersionInfo)>\r?\n",
        "",
        fbt_xml,
    )
    stripped = re.sub(r'\s+Comment="[^"]*"', "", stripped)
    stripped = stripped.replace("\r\n", "\n")
    digest = hashlib.sha3_512(stripped.encode("utf-8")).digest()
    return "v2:SHA3-512:" + base64.urlsafe_b64encode(digest).decode("ascii")


def render_inc(fb_name: str, type_hash: str, gpios, adcs, pwms, led_strips) -> str:
    ports = [x["port"] for x in gpios + adcs + pwms + led_strips]
    strids = ['"QI"_STRID'] + [f'"{p}"_STRID' for p in ports] + ['"UpdateInterval"_STRID']

    out = [
        "// Auto-generated by scripts/generate_zephyr_io.py",
        f'static constexpr StringId kGeneratedTypeNameId = "eclipse4diac::io::zephyr::{fb_name}"_STRID;',
        f'static constexpr std::string_view kGeneratedTypeHash = "{type_hash}"sv;',
        f"static constexpr size_t kNumGPIOs = {len(gpios)};",
        f"static constexpr size_t kNumADCChannels = {len(adcs)};",
        f"static constexpr size_t kNumPWMs = {len(pwms)};",
        f"static constexpr size_t kNumLEDStrips = {len(led_strips)};",
        f"static constexpr size_t kNumIOPorts = {len(ports)};",
        f"static constexpr size_t kTotalDataInputs = {len(ports) + 2};",
        f"const auto cDataInputNames = std::array{{{', '.join(strids)}}};",
        "",
    ]

    for g in gpios:
        out.append(g["decl"])
    out.append(
        "struct ZephyrGpioSpecMod { "
        "const struct gpio_dt_spec *spec; gpio_flags_t flags; };"
    )
    if gpios:
        out.append("static const ZephyrGpioSpecMod kGpioSpecMods[] = {")
        out += [f'    {{&{g["var"]}, {g["flags"]}}},' for g in gpios]
        out.append("};")
    else:
        out.append("static const ZephyrGpioSpecMod *const kGpioSpecMods = nullptr;")

    out.append("")
    if adcs:
        out.append("static const struct adc_dt_spec kAdcChannels[] = {")
        out += [f'    {a["decl"]}' for a in adcs]
        out.append("};")
    else:
        out.append("static const struct adc_dt_spec *const kAdcChannels = nullptr;")

    out.append("")
    for p in pwms:
        out.append(p["decl"])
    if pwms:
        out.append("static const struct pwm_dt_spec *const kPwmSpecs[] = {")
        out += [f'    &{p["var"]},' for p in pwms]
        out.append("};")
    else:
        out.append("static const struct pwm_dt_spec *const *const kPwmSpecs = nullptr;")

    out.append("")
    out.append(
        "struct ZephyrLedStripSpec { "
        "const struct device *dev; size_t chainLength; };"
    )
    if led_strips:
        out.append("static const ZephyrLedStripSpec kLedStripSpecs[] = {")
        out += [
            f'    {{DEVICE_DT_GET(DT_ALIAS({s["c_alias"]})), {s["chain_len"]}}},'
            for s in led_strips
        ]
        out.append("};")
    else:
        out.append("static const ZephyrLedStripSpec *const kLedStripSpecs = nullptr;")

    return "\n".join(out) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--zephyr-base", required=True)
    ap.add_argument("--edt-pickle", required=True)
    ap.add_argument("--board-name", required=True)
    ap.add_argument("--out-inc", required=True)
    ap.add_argument("--out-fbt", required=True)
    ap.add_argument("--fb-type-name", default="")
    args = ap.parse_args()

    dt_py = Path(args.zephyr_base) / "scripts" / "dts" / "python-devicetree" / "src"
    if dt_py.is_dir():
        sys.path.insert(0, str(dt_py))

    edt_pickle_path = Path(args.edt_pickle)
    with open(edt_pickle_path, "rb") as f:
        edt = pickle.load(f)

    fb_name = args.fb_type_name.strip()
    if not fb_name:
        board_id = re.sub(r"[^A-Za-z0-9_]", "_", args.board_name)
        fb_name = f"ZephyrIO_{board_id}"

    gpios, adcs, pwms, led_strips = extract_ios(edt)
    desc = f"Auto-generated Zephyr Hardware I/O Configuration ({args.board_name})"
    version_date = get_reproducible_date(edt_pickle_path)
    fbt_text = render_fbt(fb_name, desc, version_date, gpios, adcs, pwms, led_strips)
    type_hash = compute_fbt_type_hash(fbt_text)
    inc_text = render_inc(fb_name, type_hash, gpios, adcs, pwms, led_strips)

    for path_str, content in ((args.out_inc, inc_text), (args.out_fbt, fbt_text)):
        out_path = Path(path_str)
        out_path.parent.mkdir(parents=True, exist_ok=True)
        if not out_path.exists() or out_path.read_text(encoding="utf-8") != content:
            out_path.write_text(content, encoding="utf-8")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
