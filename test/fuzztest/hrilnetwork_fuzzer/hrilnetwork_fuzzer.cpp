/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "hrilnetwork_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_manager.h"
#include "hril_notification.h"
#include "hril_vendor_network_defs.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr int32_t SLOT_NUM = 2;
constexpr int32_t MAX_ERR_NUM = 10;
constexpr int32_t MAX_REG_TYPE = 2;
constexpr int32_t MAX_NOTIFY_MODE = 2;
constexpr int32_t MAX_REG_STATUS = 5;
constexpr int32_t MAX_LAC_CODE = 65535;
constexpr int32_t MAX_CELL_ID = 268435455;
constexpr int32_t MAX_RADIO_TECH = 15;
constexpr int32_t MAX_RXLEV = 99;
constexpr int32_t MAX_BER = 7;
constexpr int32_t MAX_RSRP = 97;
constexpr int32_t MAX_RSRQ = 33;
constexpr int32_t MAX_SNR = 251;
constexpr int32_t MAX_IMS_EXT_INFO = 10;
constexpr int32_t MAX_CONN_STATUS = 2;
constexpr int32_t MAX_BANDWIDTH_KHZ = 100000;
constexpr int32_t MAX_FREQ_RANGE = 4;
constexpr int32_t MAX_CHANNEL_NUM = 65535;
constexpr int32_t MAX_PCI = 503;
constexpr int32_t MAX_PLMN_CODE = 999;
constexpr int32_t MAX_NET_STATE = 3;
constexpr const char *TEST_TIME = "2022/01/01 12:00:00+08";

void FuzzRegStatusInfo(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilRegStatusInfo regStatus = {};
    regStatus.regType = static_cast<HRilRegType>(fdp.ConsumeIntegralInRange<int32_t>(1, MAX_REG_TYPE));
    regStatus.regMsgType = static_cast<HRilRegMsgType>(fdp.ConsumeIntegralInRange<int32_t>(0, 1));
    regStatus.notifyMode =
        static_cast<HRilRegNotifyMode>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_NOTIFY_MODE));
    regStatus.regStatus = static_cast<HRilRegStatus>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_REG_STATUS));
    regStatus.lacCode = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_LAC_CODE);
    regStatus.cellId = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CELL_ID);
    regStatus.actType = static_cast<HRilRadioTech>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RADIO_TECH));
    regStatus.isNrAvailable = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
    regStatus.isEnDcAvailable = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
    regStatus.isDcNrRestricted = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
    HRilManager::GetInstance().OnNetworkReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&regStatus), sizeof(HRilRegStatusInfo));
}

void FuzzSignalStrength(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilRssi rssi = {};
    rssi.gsmRssi.rxlev = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RXLEV);
    rssi.gsmRssi.ber = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_BER);
    rssi.lteRssi.rxlev = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RXLEV);
    rssi.lteRssi.rsrp = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RSRP);
    rssi.lteRssi.rsrq = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RSRQ);
    rssi.lteRssi.snr = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SNR);
    HRilManager::GetInstance().OnNetworkReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&rssi), sizeof(HRilRssi));
}

void FuzzImsRegStatus(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilImsRegStatusInfo imsReg = {};
    imsReg.notifyType = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_NOTIFY_MODE);
    imsReg.regInfo = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
    imsReg.extInfo = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_IMS_EXT_INFO);
    HRilManager::GetInstance().OnNetworkReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&imsReg), sizeof(HRilImsRegStatusInfo));
}

void FuzzPhyChannelConfig(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilPhyChannelConfig phyCfg = {};
    phyCfg.cellConnStatus = static_cast<HRilCellConnectionStatus>(
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CONN_STATUS));
    phyCfg.ratType = static_cast<HRilRadioTech>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RADIO_TECH));
    phyCfg.cellBandwidthDownlinkKhz = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_BANDWIDTH_KHZ);
    phyCfg.cellBandwidthUplinkKhz = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_BANDWIDTH_KHZ);
    phyCfg.freqRange = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_FREQ_RANGE);
    phyCfg.downlinkChannelNum = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CHANNEL_NUM);
    phyCfg.uplinkChannelNum = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CHANNEL_NUM);
    phyCfg.physicalCellId = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PCI);
    phyCfg.contextIdNum = 0;
    phyCfg.contextIds = nullptr;

    HRilChannelConfigList configList = {};
    configList.itemNum = 1;
    configList.channelConfigs = &phyCfg;
    HRilManager::GetInstance().OnNetworkReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&configList), sizeof(HRilChannelConfigList));
}

void FuzzCurrentCellInfo(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    CurrentCellInfoVendor cellInfo = {};
    cellInfo.ratType = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RADIO_TECH);
    cellInfo.mcc = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PLMN_CODE);
    cellInfo.mnc = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PLMN_CODE);

    CurrentCellInfoList cellList = {};
    cellList.itemNum = 1;
    cellList.currentCellInfo = &cellInfo;
    HRilManager::GetInstance().OnNetworkReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&cellList), sizeof(CurrentCellInfoList));
}

void DispatchNetworkNotification(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_NETWORK_CS_REG_STATUS_UPDATED:
        case HNOTI_NETWORK_PS_REG_STATUS_UPDATED:
            FuzzRegStatusInfo(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_SIGNAL_STRENGTH_UPDATED:
            FuzzSignalStrength(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_TIME_UPDATED:
        case HNOTI_NETWORK_TIME_ZONE_UPDATED:
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(TEST_TIME), strlen(TEST_TIME) + 1);
            break;
        case HNOTI_NETWORK_IMS_REG_STATUS_UPDATED:
            FuzzImsRegStatus(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_PHY_CHNL_CFG_UPDATED:
            FuzzPhyChannelConfig(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_CURRENT_CELL_UPDATED:
            FuzzCurrentCellInfo(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_RRC_CONNECTION_STATE_UPDATED:
        case HNOTI_NETWORK_RESTRICTED_STATE_UPDATED: {
            int32_t state = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_NET_STATE);
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&state), sizeof(int32_t));
            break;
        }
        default:
            break;
    }
}

void DoSomethingInterestingWithMyAPI(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return;
    }

    FuzzedDataProvider fdp(data, size);
    int32_t slotId = fdp.ConsumeIntegralInRange<int32_t>(0, SLOT_NUM - 1);
    HRilErrNumber error = static_cast<HRilErrNumber>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_ERR_NUM));

    HRilNotification notifyIds[] = {
        HNOTI_NETWORK_CS_REG_STATUS_UPDATED,
        HNOTI_NETWORK_SIGNAL_STRENGTH_UPDATED,
        HNOTI_NETWORK_TIME_UPDATED,
        HNOTI_NETWORK_TIME_ZONE_UPDATED,
        HNOTI_NETWORK_IMS_REG_STATUS_UPDATED,
        HNOTI_NETWORK_PS_REG_STATUS_UPDATED,
        HNOTI_NETWORK_PHY_CHNL_CFG_UPDATED,
        HNOTI_NETWORK_CURRENT_CELL_UPDATED,
        HNOTI_NETWORK_RRC_CONNECTION_STATE_UPDATED,
        HNOTI_NETWORK_RESTRICTED_STATE_UPDATED
    };
    constexpr size_t notifyCount = sizeof(notifyIds) / sizeof(notifyIds[0]);
    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, notifyCount - 1);

    struct ReportInfo report = {};
    report.error = error;
    report.notifyId = notifyIds[index];
    report.type = HRIL_NOTIFICATION;
    DispatchNetworkNotification(slotId, report, fdp);
}
} // namespace
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}