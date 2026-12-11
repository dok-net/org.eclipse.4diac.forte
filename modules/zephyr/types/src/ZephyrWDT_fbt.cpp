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
 *** This file was generated using the 4DIAC FORTE Export Filter 3.3.0.202611260903!
 ***
 *** Name: ZephyrWDT
 *** Description: Zephyr RTOS Hardware Watchdog Timer
 *** Version:
 ***     1.0: 2026-11-27/Dirk O. Kaar -  -
 *************************************************************************/

#include "forte/ZephyrWDT_fbt.h"

#include "forte/datatypes/forte_time.h"
#include "forte/forte_st_util.h"
#pragma region includes
#include <cstdio>
#include <errno.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/spinlock.h>
#pragma endregion includes

using namespace std::literals;
using namespace forte::literals;

namespace forte {
  namespace {
    constexpr std::string_view TypeHash ="v2:SHA3-512:GiBWGdaZw7DMi-mYbmU-TWmaRQAwksUicXoQl53E8Ae6x4aMxm6OziBVhd_B5poz_XCgI6O_YEP9ZUf3-p5t-A=="sv;

    const auto cEventInputNames = std::array{"INIT"_STRID, "REQ"_STRID};
    const auto cEventInputTypeIds = std::array{"EInit"_STRID, "Event"_STRID};
    const auto cEventOutputNames = std::array{"INITO"_STRID, "CNF"_STRID};
    const auto cEventOutputTypeIds = std::array{"EInit"_STRID, "Event"_STRID};
    const auto cDataInputNames = std::array{"QI"_STRID, "DT"_STRID, "PAUSE_IN_DEBUG"_STRID};
    const auto cDataOutputNames = std::array{"QO"_STRID, "DT_O"_STRID, "STATUS"_STRID};
    const SFBInterfaceSpec cFBInterfaceSpec = {
        .mEINames = cEventInputNames,
        .mEITypeNames = {},
        .mEONames = cEventOutputNames,
        .mEOTypeNames = {},
        .mDINames = cDataInputNames,
        .mDONames = cDataOutputNames,
        .mDIONames = {},
        .mSocketNames = {},
        .mPlugNames = {},
    };

#pragma region define WDT
#if DT_HAS_ALIAS(watchdog0)
#define FORTE_WDT_NODE DT_ALIAS(watchdog0)
#elif DT_HAS_CHOSEN(zephyr_watchdog)
#define FORTE_WDT_NODE DT_CHOSEN(zephyr_watchdog)
#elif DT_NODE_EXISTS(DT_NODELABEL(wdt0))
#define FORTE_WDT_NODE DT_NODELABEL(wdt0)
#elif DT_NODE_EXISTS(DT_NODELABEL(wdog1))
#define FORTE_WDT_NODE DT_NODELABEL(wdog1)
#else
#error "No suitable watchdog devicetree node found (define alias watchdog0)"
#endif

    const struct device *getWatchdogDevice() {
      return DEVICE_DT_GET(FORTE_WDT_NODE);
    }

    FORTE_ZephyrWDT *sActiveInstance = nullptr;
    struct k_spinlock sBridgeLock{};
    const struct device *sLockedDev = nullptr;
    int64_t sLockedTimeoutMs = 0;
    int sLockedChannel = -1;
    uint32_t sLockedPeriodMs = 500U;

    void bridgeTimerExpiry(struct k_timer *timer) {
      ARG_UNUSED(timer);
      k_spinlock_key_t key = k_spin_lock(&sBridgeLock);
      const struct device *dev = sLockedDev;
      const int ch = sLockedChannel;
      k_spin_unlock(&sBridgeLock, key);
      if (dev != nullptr && ch >= 0) {
        wdt_feed(dev, ch);
      }
    }

    K_TIMER_DEFINE(sBridgeTimer, bridgeTimerExpiry, nullptr);

    CIEC_STRING formatWdtStatus(const bool paLocked, const int64_t paTimeoutMs) {
      const char *const prefix = paLocked ? "LOCKED" : "OK";
      char sbuf[40];
      const int slen = std::snprintf(sbuf, sizeof(sbuf), "%s (%lldms)", prefix, static_cast<long long>(paTimeoutMs));
      if (slen > 0 && static_cast<size_t>(slen) < sizeof(sbuf)) {
        return CIEC_STRING(sbuf, static_cast<size_t>(slen));
      }
      if (paLocked) {
        return "LOCKED"_STRING;
      }
      return "OK"_STRING;
    }
    uint32_t computeBridgePeriodMs(const int64_t paTimeoutMs) {
      const int64_t quarter = paTimeoutMs / 4;
      const int64_t period = quarter >= 50 ? quarter : 50;
      return static_cast<uint32_t>(period);
    }

#pragma endregion define WDT
  }

  DEFINE_FIRMWARE_FB(FORTE_ZephyrWDT, "eclipse4diac::io::zephyr::ZephyrWDT"_STRID, TypeHash)

  FORTE_ZephyrWDT::FORTE_ZephyrWDT(const StringId paInstanceNameId, CFBContainer &paContainer) :
      CFunctionBlock(paContainer, cFBInterfaceSpec, paInstanceNameId),
      var_QI(0_BOOL),
      var_DT(2000000000_TIME),
      var_PAUSE_IN_DEBUG(1_BOOL),
      var_QO(0_BOOL),
      var_DT_O(0_TIME),
      var_STATUS(""_STRING),
      conn_INITO(*this, 0),
      conn_CNF(*this, 1),
      conn_QI(nullptr),
      conn_DT(nullptr),
      conn_PAUSE_IN_DEBUG(nullptr),
      conn_QO(*this, 0, var_QO),
      conn_DT_O(*this, 1, var_DT_O),
      conn_STATUS(*this, 2, var_STATUS) {
  };

#pragma region destructor
  FORTE_ZephyrWDT::~FORTE_ZephyrWDT() {
    disableWatchdog();
  }
#pragma endregion destructor

  void FORTE_ZephyrWDT::setInitialValues() {
    CFunctionBlock::setInitialValues();
    var_QI = 0_BOOL;
    var_DT = 2000000000_TIME;
    var_PAUSE_IN_DEBUG = 1_BOOL;
    var_QO = 0_BOOL;
    var_DT_O = 0_TIME;
    var_STATUS = ""_STRING;
  }

#pragma region define WDT
  void FORTE_ZephyrWDT::disableWatchdog() {
    if (sActiveInstance != this) {
      mRunning = false;
      mChannelId = -1;
      return;
    }
    if ((mRunning || mChannelId >= 0) && mWdtDev != nullptr) {
      int err = wdt_disable(mWdtDev);
      if (err < 0 && err != -EALREADY) {
        DEVLOG_WARNING("FORTE_ZephyrWDT: wdt_disable failed (%d)\n", err);
        k_spinlock_key_t key = k_spin_lock(&sBridgeLock);
        sLockedDev = mWdtDev;
        sLockedChannel = mChannelId;
        k_spin_unlock(&sBridgeLock, key);
        const uint32_t period = sLockedPeriodMs >= 10U ? sLockedPeriodMs : 10U;
        k_timer_start(&sBridgeTimer, K_MSEC(period), K_MSEC(period));
      } else {
        sLockedDev = nullptr;
        sLockedChannel = -1;
        sLockedTimeoutMs = 0;
      }
    }
    mRunning = false;
    mChannelId = -1;
    sActiveInstance = nullptr;
  }

  EMGMResponse FORTE_ZephyrWDT::changeExecutionState(const EMGMCommandType paCommand) {
    const EMGMResponse retVal = CFunctionBlock::changeExecutionState(paCommand);
    if (paCommand == EMGMCommandType::Stop || paCommand == EMGMCommandType::Kill) {
      disableWatchdog();
    }
    return retVal;
  }

  void FORTE_ZephyrWDT::executeEvent(const TEventID paEIID, CEventChainExecutionThread *const paECET) {
    switch (paEIID) {
      case scmEventINITID: {
        if (!var_QI) {
          if (sActiveInstance == this) {
            disableWatchdog();
          }
          var_QO = false_BOOL;
          var_DT_O = 0_TIME;
          var_STATUS = "Disabled"_STRING;
          sendOutputEvent(scmEventINITOID, paECET);
          break;
        }

        const struct device *const dev = getWatchdogDevice();
        if (dev == nullptr || !device_is_ready(dev)) {
          DEVLOG_ERROR("FORTE_ZephyrWDT: watchdog device not ready\n");
          var_QO = false_BOOL;
          var_DT_O = 0_TIME;
          var_STATUS = "Device not ready"_STRING;
          sendOutputEvent(scmEventINITOID, paECET);
          break;
        }

        const auto timeoutMs = var_DT.getInMilliSeconds();
        if (timeoutMs < 50) {
          DEVLOG_ERROR("FORTE_ZephyrWDT: invalid timeout\n");
          var_QO = false_BOOL;
          var_DT_O = 0_TIME;
          var_STATUS = "Invalid timeout (<50ms)"_STRING;
          sendOutputEvent(scmEventINITOID, paECET);
          break;
        }

        if (sActiveInstance != nullptr) {
          if (sActiveInstance->mWdtDev != nullptr && sActiveInstance->mChannelId >= 0) {
            wdt_feed(sActiveInstance->mWdtDev, sActiveInstance->mChannelId);
          }
          if (sActiveInstance != this) {
            DEVLOG_INFO("FORTE_ZephyrWDT: gapless handover from previous instance\n");
          }
          sActiveInstance->disableWatchdog();
        }

        mWdtDev = dev;

        struct wdt_timeout_cfg cfg{};
        cfg.window.min = 0U;
        cfg.window.max = static_cast<uint32_t>(timeoutMs);
        cfg.callback = nullptr;
        cfg.flags = WDT_FLAG_RESET_SOC;

        if (sLockedDev == mWdtDev && sLockedChannel >= 0) {
          k_timer_stop(&sBridgeTimer);
          k_spinlock_key_t key = k_spin_lock(&sBridgeLock);
          mChannelId = sLockedChannel;
          sLockedDev = nullptr;
          sLockedChannel = -1;
          k_spin_unlock(&sBridgeLock, key);
          const int64_t activeMs = sLockedTimeoutMs > 0 ? sLockedTimeoutMs : timeoutMs;
          sLockedPeriodMs = computeBridgePeriodMs(activeMs);
          wdt_feed(mWdtDev, mChannelId);
          mRunning = true;
          var_QO = true_BOOL;
          sActiveInstance = this;
          if (sLockedTimeoutMs <= 0) {
            sLockedTimeoutMs = timeoutMs;
          }
          var_DT_O.setFromMilliSeconds(sLockedTimeoutMs);
          var_STATUS = formatWdtStatus(sLockedTimeoutMs != timeoutMs, sLockedTimeoutMs);
          sendOutputEvent(scmEventINITOID, paECET);
          break;
        }

        sLockedPeriodMs = computeBridgePeriodMs(timeoutMs);
        mChannelId = wdt_install_timeout(mWdtDev, &cfg);
        if (mChannelId < 0) {
          DEVLOG_ERROR("FORTE_ZephyrWDT: wdt_install_timeout failed (%d)\n", mChannelId);
          var_QO = false_BOOL;
          var_STATUS = "Install timeout failed"_STRING;
          sendOutputEvent(scmEventINITOID, paECET);
          break;
        }

        const uint8_t options = var_PAUSE_IN_DEBUG ? WDT_OPT_PAUSE_HALTED_BY_DBG : 0U;
        int err = wdt_setup(mWdtDev, options);
        if (err == -ENOTSUP && options != 0U) {
          err = wdt_setup(mWdtDev, 0U);
        }
        if (err < 0) {
          DEVLOG_ERROR("FORTE_ZephyrWDT: wdt_setup failed (%d)\n", err);
          disableWatchdog();
          var_QO = false_BOOL;
          var_STATUS = "Setup failed"_STRING;
          sendOutputEvent(scmEventINITOID, paECET);
          break;
        }

        mRunning = true;
        var_QO = true_BOOL;
        sActiveInstance = this;
          if (sLockedTimeoutMs <= 0) {
            sLockedTimeoutMs = timeoutMs;
          }
          var_DT_O.setFromMilliSeconds(sLockedTimeoutMs);
          var_STATUS = formatWdtStatus(sLockedTimeoutMs != timeoutMs, sLockedTimeoutMs);
        sendOutputEvent(scmEventINITOID, paECET);
        break;
      }

      case scmEventREQID: {
        if (sActiveInstance != nullptr && sActiveInstance != this) {
          var_QO = false_BOOL;
          var_DT_O = 0_TIME;
          var_STATUS = "Preempted"_STRING;
          sendOutputEvent(scmEventCNFID, paECET);
          break;
        }
        if (!var_QI || !mRunning || mWdtDev == nullptr || mChannelId < 0) {
          var_QO = false_BOOL;
          var_DT_O = 0_TIME;
          var_STATUS = "Not initialized"_STRING;
          sendOutputEvent(scmEventCNFID, paECET);
          break;
        }

        int err = wdt_feed(mWdtDev, mChannelId);
        if (err < 0) {
          DEVLOG_ERROR("FORTE_ZephyrWDT: wdt_feed failed (%d)\n", err);
          var_QO = false_BOOL;
          var_STATUS = "Feed failed"_STRING;
          sendOutputEvent(scmEventCNFID, paECET);
          break;
        }

        var_QO = true_BOOL;
        var_DT_O.setFromMilliSeconds(sLockedTimeoutMs);
        sendOutputEvent(scmEventCNFID, paECET);
        break;
      }

      default:
        break;
    }
  }
#pragma endregion define WDT

  void FORTE_ZephyrWDT::readInputData(const TEventID paEIID) {
    switch (paEIID) {
      case scmEventINITID: {
        readData(0, var_QI, conn_QI);
        readData(1, var_DT, conn_DT);
        readData(2, var_PAUSE_IN_DEBUG, conn_PAUSE_IN_DEBUG);
        break;
      }
      case scmEventREQID: {
        readData(0, var_QI, conn_QI);
        break;
      }
      default:
        break;
    }
  }

  void FORTE_ZephyrWDT::writeOutputData(const TEventID paEIID) {
    switch (paEIID) {
      case scmEventINITOID: {
        writeData(3, var_QO, conn_QO);
        writeData(4, var_DT_O, conn_DT_O);
        writeData(5, var_STATUS, conn_STATUS);
        break;
      }
      case scmEventCNFID: {
        writeData(3, var_QO, conn_QO);
        writeData(4, var_DT_O, conn_DT_O);
        writeData(5, var_STATUS, conn_STATUS);
        break;
      }
      default:
        break;
    }
  }

  CIEC_ANY *FORTE_ZephyrWDT::getDI(const size_t paIndex) {
    switch (paIndex) {
      case 0: return &var_QI;
      case 1: return &var_DT;
      case 2: return &var_PAUSE_IN_DEBUG;
    }
    return nullptr;
  }

  CIEC_ANY *FORTE_ZephyrWDT::getDO(const size_t paIndex) {
    switch (paIndex) {
      case 0: return &var_QO;
      case 1: return &var_DT_O;
      case 2: return &var_STATUS;
    }
    return nullptr;
  }

  CEventConnection *FORTE_ZephyrWDT::getEOConUnchecked(const TPortId paIndex) {
    switch (paIndex) {
      case 0: return &conn_INITO;
      case 1: return &conn_CNF;
    }
    return nullptr;
  }

  CDataConnection **FORTE_ZephyrWDT::getDIConUnchecked(const TPortId paIndex) {
    switch (paIndex) {
      case 0: return &conn_QI;
      case 1: return &conn_DT;
      case 2: return &conn_PAUSE_IN_DEBUG;
    }
    return nullptr;
  }

  CDataConnection *FORTE_ZephyrWDT::getDOConUnchecked(const TPortId paIndex) {
    switch (paIndex) {
      case 0: return &conn_QO;
      case 1: return &conn_DT_O;
      case 2: return &conn_STATUS;
    }
    return nullptr;
  }
}
