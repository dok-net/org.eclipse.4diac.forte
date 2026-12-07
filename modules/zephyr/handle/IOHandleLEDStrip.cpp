/************************************************************************************
 Copyright (c) 2026 KT Elektronik GmbH
 This program and the accompanying materials are made available under the
 terms of the Eclipse Public License 2.0 which is available at
 http://www.eclipse.org/legal/epl-2.0.

 SPDX-License-Identifier: EPL-2.0

 Contributors:
  Dirk Kaar - initial API and implementation and/or initial documentation
 ************************************************************************************/

#include "IOHandleLEDStrip.h"

#ifdef CONFIG_LED_STRIP
#include <zephyr/drivers/led_strip.h>
#include <vector>
#endif

using namespace forte;

IOHandleLEDStrip::IOHandleLEDStrip(IODeviceController *paDeviceCtrl,
                                   const struct device *paStripDev,
                                   const size_t paChainLength) :
    IOHandle(paDeviceCtrl, IOMapper::Out, CIEC_ANY::e_DWORD),
    mStripDev(paStripDev),
    mChainLength(paChainLength > 0 ? paChainLength : 1) {
  if (mStripDev == nullptr || !device_is_ready(mStripDev)) {
    DEVLOG_ERROR("IOHandleLEDStrip::IOHandleLEDStrip: LED strip device not ready\n");
    return;
  }
  writeRgb(0);
}

IOHandleLEDStrip::~IOHandleLEDStrip() {
  DEVLOG_INFO("IOHandleLEDStrip dtor\n");
  writeRgb(0);
}

void IOHandleLEDStrip::get(CIEC_ANY &paState) {
  DEVLOG_DEBUG("IOHandleLEDStrip::get\n");
  static_cast<CIEC_DWORD &>(paState) = mValue;
}

void IOHandleLEDStrip::set(const CIEC_ANY &paState) {
  DEVLOG_DEBUG("IOHandleLEDStrip::set\n");
  mValue = static_cast<const CIEC_DWORD &>(paState);
  writeRgb(static_cast<uint32_t>(mValue));
}

void IOHandleLEDStrip::writeRgb(const uint32_t paRgb) {
#ifdef CONFIG_LED_STRIP
  if (mStripDev == nullptr || !device_is_ready(mStripDev)) {
    return;
  }
  const struct led_rgb pixel = {
      .r = static_cast<uint8_t>((paRgb >> 16) & 0xFFU),
      .g = static_cast<uint8_t>((paRgb >> 8) & 0xFFU),
      .b = static_cast<uint8_t>(paRgb & 0xFFU),
  };
  int rc = 0;
  if (mChainLength == 1) {
    rc = led_strip_update_rgb(mStripDev, const_cast<struct led_rgb *>(&pixel), 1);
  } else {
    std::vector<struct led_rgb> pixels(mChainLength, pixel);
    rc = led_strip_update_rgb(mStripDev, pixels.data(), pixels.size());
  }
  if (rc != 0) {
    DEVLOG_ERROR("IOHandleLEDStrip::writeRgb: led_strip_update_rgb failed (%d)\n", rc);
  }
#else
  (void) paRgb;
#endif
}

void IOHandleLEDStrip::onObserver(IOObserver *paObserver) {
  DEVLOG_INFO("IOHandleLEDStrip::onObserver\n");
  IOHandle::onObserver(paObserver);
  mDirection = paObserver->getDirection();
}

void IOHandleLEDStrip::dropObserver() {
  DEVLOG_INFO("IOHandleLEDStrip::dropObserver\n");
  IOHandle::dropObserver();
  mDirection = IOMapper::UnknownDirection;
}
