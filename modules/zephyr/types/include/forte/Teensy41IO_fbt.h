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

#pragma once

#include "forte/ZephyrIOBase.h"
#include "forte/datatypes/forte_bool.h"
#include "forte/datatypes/forte_string.h"
#include "forte/datatypes/forte_time.h"
#include "forte/forte_st_util.h"

namespace forte {
  class FORTE_Teensy41IO final : public FORTE_ZephyrIOBase {
      DECLARE_FIRMWARE_FB(FORTE_Teensy41IO)

    private:
      static const TEventID scmEventINITOID = 0;
      static const TEventID scmEventINITID = 0;

      void readInputData(TEventID paEIID) override;
      void writeOutputData(TEventID paEIID) override;
      void setInitialValues() override;

#pragma region remove executeEvent()
      // void executeEvent(TEventID paEIID, CEventChainExecutionThread *const paECET) override;
#pragma endregion remove executeEvent()

#pragma region define IOs
      static const size_t numberOfGPIOs = 24;
      static const size_t numberOfADCChannels = 10;
      static const size_t numberOfPWMs = 6;

      void setConfig() override;
      void onStartup(CEventChainExecutionThread *const paECET) override;
#pragma endregion define IOs

    public:
      FORTE_Teensy41IO(StringId paInstanceNameId, CFBContainer &paContainer);
#pragma region destructor
      ~FORTE_Teensy41IO() override;
#pragma endregion destructor

      CIEC_BOOL var_QI;
      CIEC_STRING var_LED0;
      CIEC_STRING var_SW0;
      CIEC_STRING var_D3;
      CIEC_STRING var_D10;
      CIEC_STRING var_D11;
      CIEC_STRING var_D12;
      CIEC_STRING var_D24;
      CIEC_STRING var_D25;
      CIEC_STRING var_D26;
      CIEC_STRING var_D27;
      CIEC_STRING var_D28;
      CIEC_STRING var_D29;
      CIEC_STRING var_D30;
      CIEC_STRING var_D31;
      CIEC_STRING var_D32;
      CIEC_STRING var_D33;
      CIEC_STRING var_D34;
      CIEC_STRING var_D35;
      CIEC_STRING var_D36;
      CIEC_STRING var_D37;
      CIEC_STRING var_D38;
      CIEC_STRING var_D39;
      CIEC_STRING var_D40;
      CIEC_STRING var_D41;
      CIEC_STRING var_ADC_CH_0;
      CIEC_STRING var_ADC_CH_1;
      CIEC_STRING var_ADC_CH_2;
      CIEC_STRING var_ADC_CH_3;
      CIEC_STRING var_ADC_CH_4;
      CIEC_STRING var_ADC_CH_5;
      CIEC_STRING var_ADC_CH_6;
      CIEC_STRING var_ADC_CH_7;
      CIEC_STRING var_ADC_CH_8;
      CIEC_STRING var_ADC_CH_9;
      CIEC_STRING var_PWM0;
      CIEC_STRING var_PWM1;
      CIEC_STRING var_PWM2;
      CIEC_STRING var_PWM3;
      CIEC_STRING var_PWM4;
      CIEC_STRING var_PWM5;
      CIEC_TIME var_UpdateInterval;

      CIEC_BOOL var_QO;
      CIEC_STRING var_STATUS;

      CEventConnection conn_INITO;

      CDataConnection *conn_QI;
      CDataConnection *conn_LED0;
      CDataConnection *conn_SW0;
      CDataConnection *conn_D3;
      CDataConnection *conn_D10;
      CDataConnection *conn_D11;
      CDataConnection *conn_D12;
      CDataConnection *conn_D24;
      CDataConnection *conn_D25;
      CDataConnection *conn_D26;
      CDataConnection *conn_D27;
      CDataConnection *conn_D28;
      CDataConnection *conn_D29;
      CDataConnection *conn_D30;
      CDataConnection *conn_D31;
      CDataConnection *conn_D32;
      CDataConnection *conn_D33;
      CDataConnection *conn_D34;
      CDataConnection *conn_D35;
      CDataConnection *conn_D36;
      CDataConnection *conn_D37;
      CDataConnection *conn_D38;
      CDataConnection *conn_D39;
      CDataConnection *conn_D40;
      CDataConnection *conn_D41;
      CDataConnection *conn_ADC_CH_0;
      CDataConnection *conn_ADC_CH_1;
      CDataConnection *conn_ADC_CH_2;
      CDataConnection *conn_ADC_CH_3;
      CDataConnection *conn_ADC_CH_4;
      CDataConnection *conn_ADC_CH_5;
      CDataConnection *conn_ADC_CH_6;
      CDataConnection *conn_ADC_CH_7;
      CDataConnection *conn_ADC_CH_8;
      CDataConnection *conn_ADC_CH_9;
      CDataConnection *conn_PWM0;
      CDataConnection *conn_PWM1;
      CDataConnection *conn_PWM2;
      CDataConnection *conn_PWM3;
      CDataConnection *conn_PWM4;
      CDataConnection *conn_PWM5;
      CDataConnection *conn_UpdateInterval;

      COutDataConnection<CIEC_BOOL> conn_QO;
      COutDataConnection<CIEC_STRING> conn_STATUS;

      CIEC_ANY *getDI(size_t) override;
      CIEC_ANY *getDO(size_t) override;
      CEventConnection *getEOConUnchecked(TPortId) override;
      CDataConnection **getDIConUnchecked(TPortId) override;
      CDataConnection *getDOConUnchecked(TPortId) override;
  };
}
