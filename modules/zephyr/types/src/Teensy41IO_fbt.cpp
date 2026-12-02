/*************************************************************************
 *** Copyright (c) 2024, 2026 KT Elektronik GmbH
 ***
 *** This program and the accompanying materials are made
 *** available under the terms of the Eclipse Public License 2.0
 *** which is available at https://eclipse.org
 ***
 *** SPDX-License-Identifier: EPL-2.0
 ***
 *** FORTE Library Element
 ***
 *** This file was generated using the 4DIAC FORTE Export Filter 3.2.100.202609091534!
 ***
 *** Name: Teensy41IO
 *** Description: PJRC Teensy 4.1 Hardware I/O Configuration
 *** Version:
 ***     1.1: 2026-11-30/Dirk O. Kaar -  -
 *************************************************************************/

#include "forte/Teensy41IO_fbt.h"

#include "forte/datatypes/forte_time.h"
#include "forte/forte_st_util.h"
#pragma region includes
#include <IOHandleGPIODescriptor.h>
#include <IOHandleADCDescriptor.h>
#include <IOHandlePWMDescriptor.h>
#include "IODeviceController.h"
#pragma endregion includes

using namespace std::literals;
using namespace forte::literals;

namespace forte {
  namespace {
    constexpr std::string_view TypeHash ="v2:SHA3-512:N7NI77htj0AxwV3uWNPW-1LaHIqYWmnl4OxgQ0Uw01T5gJguZtUrb8l5SPDBwjbGemRKA5dwThaCOLzCR96NSg=="sv;

    const auto cEventInputNames = std::array{"INIT"_STRID};
    const auto cEventInputTypeIds = std::array{"EInit"_STRID};
    const auto cEventOutputNames = std::array{"INITO"_STRID};
    const auto cEventOutputTypeIds = std::array{"EInit"_STRID};
    const auto cDataInputNames = std::array{
        "QI"_STRID,
        "LED0"_STRID, "SW0"_STRID, "D3"_STRID, "D10"_STRID, "D11"_STRID, "D12"_STRID,
        "D24"_STRID, "D25"_STRID, "D26"_STRID, "D27"_STRID, "D28"_STRID, "D29"_STRID,
        "D30"_STRID, "D31"_STRID, "D32"_STRID, "D33"_STRID, "D34"_STRID, "D35"_STRID,
        "D36"_STRID, "D37"_STRID, "D38"_STRID, "D39"_STRID, "D40"_STRID, "D41"_STRID,
        "ADC_CH_0"_STRID, "ADC_CH_1"_STRID, "ADC_CH_2"_STRID, "ADC_CH_3"_STRID, "ADC_CH_4"_STRID,
        "ADC_CH_5"_STRID, "ADC_CH_6"_STRID, "ADC_CH_7"_STRID, "ADC_CH_8"_STRID, "ADC_CH_9"_STRID,
        "PWM0"_STRID, "PWM1"_STRID, "PWM2"_STRID, "PWM3"_STRID, "PWM4"_STRID, "PWM5"_STRID,
        "UpdateInterval"_STRID};
    const auto cDataOutputNames = std::array{"QO"_STRID, "STATUS"_STRID};
    const SFBInterfaceSpec cFBInterfaceSpec = {
        .mEINames = cEventInputNames,
        .mEITypeNames = cEventInputTypeIds,
        .mEONames = cEventOutputNames,
        .mEOTypeNames = cEventOutputTypeIds,
        .mDINames = cDataInputNames,
        .mDONames = cDataOutputNames,
        .mDIONames = {},
        .mSocketNames = {},
        .mPlugNames = {},
    };
  }

  DEFINE_FIRMWARE_FB(FORTE_Teensy41IO, "eclipse4diac::io::zephyr::Teensy41IO"_STRID, TypeHash)

#pragma region base class spec
  FORTE_Teensy41IO::FORTE_Teensy41IO(const StringId paInstanceNameId, CFBContainer &paContainer) :
      FORTE_ZephyrIOBase(paContainer, cFBInterfaceSpec, paInstanceNameId),
      var_QI(0_BOOL),
      var_LED0(""_STRING),
      var_SW0(""_STRING),
      var_D3(""_STRING),
      var_D10(""_STRING),
      var_D11(""_STRING),
      var_D12(""_STRING),
      var_D24(""_STRING),
      var_D25(""_STRING),
      var_D26(""_STRING),
      var_D27(""_STRING),
      var_D28(""_STRING),
      var_D29(""_STRING),
      var_D30(""_STRING),
      var_D31(""_STRING),
      var_D32(""_STRING),
      var_D33(""_STRING),
      var_D34(""_STRING),
      var_D35(""_STRING),
      var_D36(""_STRING),
      var_D37(""_STRING),
      var_D38(""_STRING),
      var_D39(""_STRING),
      var_D40(""_STRING),
      var_D41(""_STRING),
      var_ADC_CH_0(""_STRING),
      var_ADC_CH_1(""_STRING),
      var_ADC_CH_2(""_STRING),
      var_ADC_CH_3(""_STRING),
      var_ADC_CH_4(""_STRING),
      var_ADC_CH_5(""_STRING),
      var_ADC_CH_6(""_STRING),
      var_ADC_CH_7(""_STRING),
      var_ADC_CH_8(""_STRING),
      var_ADC_CH_9(""_STRING),
      var_PWM0(""_STRING),
      var_PWM1(""_STRING),
      var_PWM2(""_STRING),
      var_PWM3(""_STRING),
      var_PWM4(""_STRING),
      var_PWM5(""_STRING),
      var_UpdateInterval(40000000_TIME),
      var_QO(0_BOOL),
      var_STATUS(""_STRING),
      conn_INITO(*this, 0),
      conn_QI(nullptr),
      conn_LED0(nullptr),
      conn_SW0(nullptr),
      conn_D3(nullptr),
      conn_D10(nullptr),
      conn_D11(nullptr),
      conn_D12(nullptr),
      conn_D24(nullptr),
      conn_D25(nullptr),
      conn_D26(nullptr),
      conn_D27(nullptr),
      conn_D28(nullptr),
      conn_D29(nullptr),
      conn_D30(nullptr),
      conn_D31(nullptr),
      conn_D32(nullptr),
      conn_D33(nullptr),
      conn_D34(nullptr),
      conn_D35(nullptr),
      conn_D36(nullptr),
      conn_D37(nullptr),
      conn_D38(nullptr),
      conn_D39(nullptr),
      conn_D40(nullptr),
      conn_D41(nullptr),
      conn_ADC_CH_0(nullptr),
      conn_ADC_CH_1(nullptr),
      conn_ADC_CH_2(nullptr),
      conn_ADC_CH_3(nullptr),
      conn_ADC_CH_4(nullptr),
      conn_ADC_CH_5(nullptr),
      conn_ADC_CH_6(nullptr),
      conn_ADC_CH_7(nullptr),
      conn_ADC_CH_8(nullptr),
      conn_ADC_CH_9(nullptr),
      conn_PWM0(nullptr),
      conn_PWM1(nullptr),
      conn_PWM2(nullptr),
      conn_PWM3(nullptr),
      conn_PWM4(nullptr),
      conn_PWM5(nullptr),
      conn_UpdateInterval(nullptr),
      conn_QO(*this, 0, var_QO),
      conn_STATUS(*this, 1, var_STATUS) {
  };

  FORTE_Teensy41IO::~FORTE_Teensy41IO() {
    deInit(nullptr, false);
  }
#pragma endregion base class spec

  void FORTE_Teensy41IO::setInitialValues() {
    CFunctionBlock::setInitialValues();
    var_QI = 0_BOOL;
    var_LED0 = ""_STRING;
    var_SW0 = ""_STRING;
    var_D3 = ""_STRING;
    var_D10 = ""_STRING;
    var_D11 = ""_STRING;
    var_D12 = ""_STRING;
    var_D24 = ""_STRING;
    var_D25 = ""_STRING;
    var_D26 = ""_STRING;
    var_D27 = ""_STRING;
    var_D28 = ""_STRING;
    var_D29 = ""_STRING;
    var_D30 = ""_STRING;
    var_D31 = ""_STRING;
    var_D32 = ""_STRING;
    var_D33 = ""_STRING;
    var_D34 = ""_STRING;
    var_D35 = ""_STRING;
    var_D36 = ""_STRING;
    var_D37 = ""_STRING;
    var_D38 = ""_STRING;
    var_D39 = ""_STRING;
    var_D40 = ""_STRING;
    var_D41 = ""_STRING;
    var_ADC_CH_0 = ""_STRING;
    var_ADC_CH_1 = ""_STRING;
    var_ADC_CH_2 = ""_STRING;
    var_ADC_CH_3 = ""_STRING;
    var_ADC_CH_4 = ""_STRING;
    var_ADC_CH_5 = ""_STRING;
    var_ADC_CH_6 = ""_STRING;
    var_ADC_CH_7 = ""_STRING;
    var_ADC_CH_8 = ""_STRING;
    var_ADC_CH_9 = ""_STRING;
    var_PWM0 = ""_STRING;
    var_PWM1 = ""_STRING;
    var_PWM2 = ""_STRING;
    var_PWM3 = ""_STRING;
    var_PWM4 = ""_STRING;
    var_PWM5 = ""_STRING;
    var_UpdateInterval = 40000000_TIME;
    var_QO = 0_BOOL;
    var_STATUS = ""_STRING;
  }

#pragma region remove executeEvent()
  // using FORTE_ZephyrIOBase::executeEvent
#pragma endregion remove executeEvent()

  void FORTE_Teensy41IO::readInputData(const TEventID paEIID) {
    switch(paEIID) {
      case scmEventINITID: {
        readData(0, var_QI, conn_QI);
        readData(1, var_LED0, conn_LED0);
        readData(2, var_SW0, conn_SW0);
        readData(3, var_D3, conn_D3);
        readData(4, var_D10, conn_D10);
        readData(5, var_D11, conn_D11);
        readData(6, var_D12, conn_D12);
        readData(7, var_D24, conn_D24);
        readData(8, var_D25, conn_D25);
        readData(9, var_D26, conn_D26);
        readData(10, var_D27, conn_D27);
        readData(11, var_D28, conn_D28);
        readData(12, var_D29, conn_D29);
        readData(13, var_D30, conn_D30);
        readData(14, var_D31, conn_D31);
        readData(15, var_D32, conn_D32);
        readData(16, var_D33, conn_D33);
        readData(17, var_D34, conn_D34);
        readData(18, var_D35, conn_D35);
        readData(19, var_D36, conn_D36);
        readData(20, var_D37, conn_D37);
        readData(21, var_D38, conn_D38);
        readData(22, var_D39, conn_D39);
        readData(23, var_D40, conn_D40);
        readData(24, var_D41, conn_D41);
        readData(25, var_ADC_CH_0, conn_ADC_CH_0);
        readData(26, var_ADC_CH_1, conn_ADC_CH_1);
        readData(27, var_ADC_CH_2, conn_ADC_CH_2);
        readData(28, var_ADC_CH_3, conn_ADC_CH_3);
        readData(29, var_ADC_CH_4, conn_ADC_CH_4);
        readData(30, var_ADC_CH_5, conn_ADC_CH_5);
        readData(31, var_ADC_CH_6, conn_ADC_CH_6);
        readData(32, var_ADC_CH_7, conn_ADC_CH_7);
        readData(33, var_ADC_CH_8, conn_ADC_CH_8);
        readData(34, var_ADC_CH_9, conn_ADC_CH_9);
        readData(35, var_PWM0, conn_PWM0);
        readData(36, var_PWM1, conn_PWM1);
        readData(37, var_PWM2, conn_PWM2);
        readData(38, var_PWM3, conn_PWM3);
        readData(39, var_PWM4, conn_PWM4);
        readData(40, var_PWM5, conn_PWM5);
        readData(41, var_UpdateInterval, conn_UpdateInterval);
        break;
      }
      default:
        break;
    }
  }

  void FORTE_Teensy41IO::writeOutputData(const TEventID paEIID) {
    switch(paEIID) {
      case scmEventINITOID: {
        writeData(42, var_QO, conn_QO);
        writeData(43, var_STATUS, conn_STATUS);
        break;
      }
      default:
        break;
    }
  }

  CIEC_ANY *FORTE_Teensy41IO::getDI(const size_t paIndex) {
    switch(paIndex) {
      case 0: return &var_QI;
      case 1: return &var_LED0;
      case 2: return &var_SW0;
      case 3: return &var_D3;
      case 4: return &var_D10;
      case 5: return &var_D11;
      case 6: return &var_D12;
      case 7: return &var_D24;
      case 8: return &var_D25;
      case 9: return &var_D26;
      case 10: return &var_D27;
      case 11: return &var_D28;
      case 12: return &var_D29;
      case 13: return &var_D30;
      case 14: return &var_D31;
      case 15: return &var_D32;
      case 16: return &var_D33;
      case 17: return &var_D34;
      case 18: return &var_D35;
      case 19: return &var_D36;
      case 20: return &var_D37;
      case 21: return &var_D38;
      case 22: return &var_D39;
      case 23: return &var_D40;
      case 24: return &var_D41;
      case 25: return &var_ADC_CH_0;
      case 26: return &var_ADC_CH_1;
      case 27: return &var_ADC_CH_2;
      case 28: return &var_ADC_CH_3;
      case 29: return &var_ADC_CH_4;
      case 30: return &var_ADC_CH_5;
      case 31: return &var_ADC_CH_6;
      case 32: return &var_ADC_CH_7;
      case 33: return &var_ADC_CH_8;
      case 34: return &var_ADC_CH_9;
      case 35: return &var_PWM0;
      case 36: return &var_PWM1;
      case 37: return &var_PWM2;
      case 38: return &var_PWM3;
      case 39: return &var_PWM4;
      case 40: return &var_PWM5;
      case 41: return &var_UpdateInterval;
    }
    return nullptr;
  }

  CIEC_ANY *FORTE_Teensy41IO::getDO(const size_t paIndex) {
    switch(paIndex) {
      case 0: return &var_QO;
      case 1: return &var_STATUS;
    }
    return nullptr;
  }

  CEventConnection *FORTE_Teensy41IO::getEOConUnchecked(const TPortId paIndex) {
    switch(paIndex) {
      case 0: return &conn_INITO;
    }
    return nullptr;
  }

  CDataConnection **FORTE_Teensy41IO::getDIConUnchecked(const TPortId paIndex) {
    switch(paIndex) {
      case 0: return &conn_QI;
      case 1: return &conn_LED0;
      case 2: return &conn_SW0;
      case 3: return &conn_D3;
      case 4: return &conn_D10;
      case 5: return &conn_D11;
      case 6: return &conn_D12;
      case 7: return &conn_D24;
      case 8: return &conn_D25;
      case 9: return &conn_D26;
      case 10: return &conn_D27;
      case 11: return &conn_D28;
      case 12: return &conn_D29;
      case 13: return &conn_D30;
      case 14: return &conn_D31;
      case 15: return &conn_D32;
      case 16: return &conn_D33;
      case 17: return &conn_D34;
      case 18: return &conn_D35;
      case 19: return &conn_D36;
      case 20: return &conn_D37;
      case 21: return &conn_D38;
      case 22: return &conn_D39;
      case 23: return &conn_D40;
      case 24: return &conn_D41;
      case 25: return &conn_ADC_CH_0;
      case 26: return &conn_ADC_CH_1;
      case 27: return &conn_ADC_CH_2;
      case 28: return &conn_ADC_CH_3;
      case 29: return &conn_ADC_CH_4;
      case 30: return &conn_ADC_CH_5;
      case 31: return &conn_ADC_CH_6;
      case 32: return &conn_ADC_CH_7;
      case 33: return &conn_ADC_CH_8;
      case 34: return &conn_ADC_CH_9;
      case 35: return &conn_PWM0;
      case 36: return &conn_PWM1;
      case 37: return &conn_PWM2;
      case 38: return &conn_PWM3;
      case 39: return &conn_PWM4;
      case 40: return &conn_PWM5;
      case 41: return &conn_UpdateInterval;
    }
    return nullptr;
  }

  CDataConnection *FORTE_Teensy41IO::getDOConUnchecked(const TPortId paIndex) {
    switch(paIndex) {
      case 0: return &conn_QO;
      case 1: return &conn_STATUS;
    }
    return nullptr;
  }
#pragma region define IOs
  namespace {
#if !DT_NODE_EXISTS(DT_PATH(zephyr_user)) || !DT_NODE_HAS_PROP(DT_PATH(zephyr_user), digital_gpios) || \
    !DT_NODE_HAS_PROP(DT_PATH(zephyr_user), io_channels)
#error "No suitable devicetree overlay specified"
#endif

    struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
    struct gpio_dt_spec sw0 = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

#define DIGITAL_GPIO_SPEC_AND_COMMA(node_id, prop, idx) GPIO_DT_SPEC_GET_BY_IDX(node_id, prop, idx),

    const struct gpio_dt_spec user_gpios[] = {
        DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user), digital_gpios, DIGITAL_GPIO_SPEC_AND_COMMA)};

    struct gpio_spec_mod {
        const gpio_dt_spec *spec;
        gpio_flags_t flags;
    };

    const gpio_spec_mod gpio_spec_mods[] = {
        {&led0, GPIO_OUTPUT},
        {&sw0, GPIO_INPUT | GPIO_INT_EDGE_BOTH},
        {user_gpios + 0, GPIO_INPUT | GPIO_OUTPUT},   // D3
        {user_gpios + 1, GPIO_INPUT | GPIO_OUTPUT},   // D10
        {user_gpios + 2, GPIO_INPUT | GPIO_OUTPUT},   // D11
        {user_gpios + 3, GPIO_INPUT | GPIO_OUTPUT},   // D12
        {user_gpios + 4, GPIO_INPUT | GPIO_OUTPUT},   // D24
        {user_gpios + 5, GPIO_INPUT | GPIO_OUTPUT},   // D25
        {user_gpios + 6, GPIO_INPUT | GPIO_OUTPUT},   // D26
        {user_gpios + 7, GPIO_INPUT | GPIO_OUTPUT},   // D27
        {user_gpios + 8, GPIO_INPUT | GPIO_OUTPUT},   // D28
        {user_gpios + 9, GPIO_INPUT | GPIO_OUTPUT},   // D29
        {user_gpios + 10, GPIO_INPUT | GPIO_OUTPUT},  // D30
        {user_gpios + 11, GPIO_INPUT | GPIO_OUTPUT},  // D31
        {user_gpios + 12, GPIO_INPUT | GPIO_OUTPUT},  // D32
        {user_gpios + 13, GPIO_INPUT | GPIO_OUTPUT},  // D33
        {user_gpios + 14, GPIO_INPUT | GPIO_OUTPUT},  // D34
        {user_gpios + 15, GPIO_INPUT | GPIO_OUTPUT},  // D35
        {user_gpios + 16, GPIO_INPUT | GPIO_OUTPUT},  // D36
        {user_gpios + 17, GPIO_INPUT | GPIO_OUTPUT},  // D37
        {user_gpios + 18, GPIO_INPUT | GPIO_OUTPUT},  // D38
        {user_gpios + 19, GPIO_INPUT | GPIO_OUTPUT},  // D39
        {user_gpios + 20, GPIO_INPUT | GPIO_OUTPUT},  // D40
        {user_gpios + 21, GPIO_INPUT | GPIO_OUTPUT},  // D41
    };

#define ADC_SPEC_AND_COMMA(node_id, prop, idx) ADC_DT_SPEC_GET_BY_IDX(node_id, idx),

    // Data of ADC io-channels specified in devicetree.
    const struct adc_dt_spec adc_channels[] = {
        DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user), io_channels, ADC_SPEC_AND_COMMA)};

    struct pwm_dt_spec pwm0 = PWM_DT_SPEC_GET(DT_ALIAS(pwm0));
    struct pwm_dt_spec pwm1 = PWM_DT_SPEC_GET(DT_ALIAS(pwm1));
    struct pwm_dt_spec pwm2 = PWM_DT_SPEC_GET(DT_ALIAS(pwm2));
    struct pwm_dt_spec pwm3 = PWM_DT_SPEC_GET(DT_ALIAS(pwm3));
    struct pwm_dt_spec pwm4 = PWM_DT_SPEC_GET(DT_ALIAS(pwm4));
    struct pwm_dt_spec pwm5 = PWM_DT_SPEC_GET(DT_ALIAS(pwm5));
    pwm_dt_spec *pwm_specs[] = {
        &pwm0,
        &pwm1,
        &pwm2,
        &pwm3,
        &pwm4,
        &pwm5,
    };
  }; // namespace

  void FORTE_Teensy41IO::setConfig() {
    ::IODeviceController::Config config;
    config.updateInterval =
        static_cast<CIEC_TIME *>(getDI(FORTE_ZephyrIOBase::initialDIOffset + FORTE_Teensy41IO::numberOfGPIOs +
                                       FORTE_Teensy41IO::numberOfADCChannels +
                                       FORTE_Teensy41IO::numberOfPWMs))
            ->getInMilliSeconds();
    getDeviceController()->setConfig(&config);
  }

  void FORTE_Teensy41IO::onStartup(CEventChainExecutionThread *const paECET) {
    if (FORTE_Teensy41IO::numberOfGPIOs != ARRAY_SIZE(gpio_spec_mods)) {
      DEVLOG_ERROR("FORTE_Teensy41IO::onStartup: GPIO count configuration mismatch\n");
    } else {
      for (size_t i = 0; i < FORTE_Teensy41IO::numberOfGPIOs; i++) {
        const auto id = std::string(*static_cast<CIEC_STRING *>(getDI(FORTE_ZephyrIOBase::initialDIOffset + i)));
        if (id.empty()) {
          continue;
        }
        if (!gpio_spec_mods[i].spec) {
          DEVLOG_ERROR("FORTE_Teensy41IO::onStartup: id %s, device spec is null\n", id.c_str());
          continue;
        }
        IOHandleGPIODescriptor descr(id, (gpio_spec_mods[i].flags & GPIO_OUTPUT) ? IOMapper::Out : IOMapper::In,
                                     gpio_spec_mods[i].spec, gpio_spec_mods[i].flags);
        initHandle(descr);
      }
    }

    if (FORTE_Teensy41IO::numberOfADCChannels != ARRAY_SIZE(adc_channels)) {
      DEVLOG_ERROR("FORTE_Teensy41IO::onStartup: ADC channel count configuration mismatch\n");
    } else {
      for (size_t i = 0; i < FORTE_Teensy41IO::numberOfADCChannels; i++) {
        const auto id = std::string(*static_cast<CIEC_STRING *>(
            getDI(FORTE_ZephyrIOBase::initialDIOffset + FORTE_Teensy41IO::numberOfGPIOs + i)));
        if (id.empty()) {
          continue;
        }
        if (!adc_is_ready_dt(&adc_channels[i])) {
          DEVLOG_ERROR("FORTE_Teensy41IO::onStartup: id %s ADC controller device %s not ready\n", id.c_str(),
                       adc_channels[i].dev->name);
          continue;
        }
        IOHandleADCDescriptor descr(id, &adc_channels[i]);
        initHandle(descr);
      }
    }

    if (FORTE_Teensy41IO::numberOfPWMs != ARRAY_SIZE(pwm_specs)) {
      DEVLOG_ERROR("FORTE_Teensy41IO::onStartup: PWM count configuration mismatch\n");
    } else {
      for (size_t i = 0; i < FORTE_Teensy41IO::numberOfPWMs; i++) {
        const auto id = std::string(*static_cast<CIEC_STRING *>(getDI(FORTE_ZephyrIOBase::initialDIOffset +
                                                                      FORTE_Teensy41IO::numberOfGPIOs +
                                                                      FORTE_Teensy41IO::numberOfADCChannels + i)));
        if (id.empty()) {
          continue;
        }
        if (!pwm_is_ready_dt(pwm_specs[i])) {
          DEVLOG_ERROR("FORTE_Teensy41IO::onStartup: id %s, PWM device %s not ready\n", id.c_str(),
                       pwm_specs[i]->dev->name);
          continue;
        }
        IOHandlePWMDescriptor descr(id, pwm_specs[i]);
        initHandle(descr);
      }
    }

    FORTE_ZephyrIOBase::onStartup(paECET);
  }
#pragma endregion define IOs

}
