/*************************************************************************
 *** Copyright (c) 2024 KT Elektronik GmbH
 ***
 *** This program and the accompanying materials are made
 *** available under the terms of the Eclipse Public License 2.0
 *** which is available at https://www.eclipse.org/legal/epl-2.0/
 ***
 *** SPDX-License-Identifier: EPL-2.0
 ***
 *** FORTE Library Element
 ***
 *** This file was generated using the 4DIAC FORTE Export Filter 3.2.100.202609091534!
 ***
 *** Name: ZephyrIO
 *** Description: Template for Modular IO with boards running Zephyr OS
 *** Version:
 ***     1.0: 2024-01-12/Dirk Kaar -  -
 *************************************************************************/

#include "forte/ZephyrIO_fbt.h"

#include "forte/datatypes/forte_bool.h"
#include "forte/datatypes/forte_string.h"
#include "forte/datatypes/forte_time.h"
#include "forte/iec61131_functions.h"
#include "forte/datatypes/forte_array_common.h"
#include "forte/datatypes/forte_array.h"
#include "forte/datatypes/forte_array_fixed.h"
#include "forte/datatypes/forte_array_variable.h"

#pragma region driver includes
#include "IODeviceController.h"
#include <IOHandleGPIODescriptor.h>

#include <zephyr/drivers/gpio.h>
#pragma endregion driver includes

using namespace std::literals;
using namespace forte::literals;

namespace forte {
  namespace {
    constexpr std::string_view TypeHash =""sv;

    const auto cEventInputNames = std::array{"INIT"_STRID};
    const auto cEventInputTypeIds = std::array{"EInit"_STRID};
    const auto cEventOutputNames = std::array{"INITO"_STRID};
    const auto cEventOutputTypeIds = std::array{"EInit"_STRID};
    const auto cDataInputNames = std::array{"QI"_STRID, "UpdateInterval"_STRID};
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

  DEFINE_FIRMWARE_FB(FORTE_ZephyrIO, "eclipse4diac::io::zephyr::ZephyrIO"_STRID, TypeHash)

#pragma region base class spec
  FORTE_ZephyrIO::FORTE_ZephyrIO(const StringId paInstanceNameId, CFBContainer &paContainer) :
      FORTE_ZephyrIOBase(paContainer, cFBInterfaceSpec, paInstanceNameId),
      var_QI(0_BOOL),
      var_UpdateInterval(40000000_TIME),
      var_QO(0_BOOL),
      var_STATUS(""_STRING),
      conn_INITO(*this, 0),
      conn_QI(nullptr),
      conn_UpdateInterval(nullptr),
      conn_QO(*this, 0, var_QO),
      conn_STATUS(*this, 1, var_STATUS) {
  };

  FORTE_ZephyrIO::~FORTE_ZephyrIO() {
    deInit(nullptr, false);
  }
#pragma endregion base class spec

  void FORTE_ZephyrIO::setInitialValues() {
    CFunctionBlock::setInitialValues();
    var_QI = 0_BOOL;
    var_UpdateInterval = 40000000_TIME;
    var_QO = 0_BOOL;
    var_STATUS = ""_STRING;
  }

#pragma region remove executeEvent()
      // using FORTE_ZephyrIOBase::executeEvent
#pragma endregion remove executeEvent()

  void FORTE_ZephyrIO::readInputData(const TEventID paEIID) {
    switch (paEIID) {
      case scmEventINITID: {
        readData(0, var_QI, conn_QI);
        readData(1, var_UpdateInterval, conn_UpdateInterval);
        break;
      }
      default: break;
    }
  }

  void FORTE_ZephyrIO::writeOutputData(const TEventID paEIID) {
    switch (paEIID) {
      case scmEventINITOID: {
        writeData(cFBInterfaceSpec.getNumDIs() + 0, var_QO, conn_QO);
        writeData(cFBInterfaceSpec.getNumDIs() + 1, var_STATUS, conn_STATUS);
        break;
      }
      default: break;
    }
  }

  CIEC_ANY *FORTE_ZephyrIO::getDI(const size_t paIndex) {
    switch (paIndex) {
      case 0: return &var_QI;
      case 1: return &var_UpdateInterval;
    }
    return nullptr;
  }

  CIEC_ANY *FORTE_ZephyrIO::getDO(const size_t paIndex) {
    switch (paIndex) {
      case 0: return &var_QO;
      case 1: return &var_STATUS;
    }
    return nullptr;
  }

  CEventConnection *FORTE_ZephyrIO::getEOConUnchecked(const TPortId paIndex) {
    switch (paIndex) {
      case 0: return &conn_INITO;
    }
    return nullptr;
  }

  CDataConnection **FORTE_ZephyrIO::getDIConUnchecked(const TPortId paIndex) {
    switch (paIndex) {
      case 0: return &conn_QI;
      case 1: return &conn_UpdateInterval;
    }
    return nullptr;
  }

  CDataConnection *FORTE_ZephyrIO::getDOConUnchecked(const TPortId paIndex) {
    switch (paIndex) {
      case 0: return &conn_QO;
      case 1: return &conn_STATUS;
    }
    return nullptr;
  }

#pragma region custom IO implementation
  void FORTE_ZephyrIO::setConfig() {
    ::IODeviceController::Config config;
    config.updateInterval = static_cast<unsigned int>(var_UpdateInterval.getInMilliSeconds());
    getDeviceController()->setConfig(&config);
  }

  void FORTE_ZephyrIO::onStartup(CEventChainExecutionThread *const paECET) {
    // Initialize handles
    for (size_t i = 0; i < FORTE_ZephyrIO::numberOfIOs; i++) {
      const auto id = std::string(*static_cast<CIEC_STRING *>(getDI(FORTE_ZephyrIOBase::initialDIOffset + i)));
      // do not use verbatim, only for reference to copy & paste in FBT instance class:
      const gpio_dt_spec *spec = nullptr;
      gpio_flags_t flags = 0;
      if (!spec) {
        DEVLOG_ERROR("FORTE_ZephyrIO::onStartup: id %s, device spec is null\n", id.c_str());
        continue;
      }
      IOHandleGPIODescriptor descr(id, IOMapper::Out, spec, flags);
      initHandle(descr);
    }

    FORTE_ZephyrIOBase::onStartup(paECET);
  }
#pragma endregion custom IO implementation
} // namespace forte
