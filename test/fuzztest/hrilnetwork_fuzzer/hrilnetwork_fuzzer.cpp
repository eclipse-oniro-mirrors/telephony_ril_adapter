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
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_vendor_network_defs.h"
#include "hril_manager.h"
#include "hril_notification.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
constexpr int32_t SLOT_NUM = 2;
constexpr const char *TEST_TIME = "2022/01/01 12:00:00+08";

void DoSomethingInterestingWithMyAPI(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return;
    }

    FuzzedDataProvider fdp(data, size);
    int32_t slotId = fdp.ConsumeIntegralInRange<int32_t>(0, SLOT_NUM - 1);
    HRilErrNumber error = static_cast<HRilErrNumber>(fdp.ConsumeIntegralInRange<int32_t>(0, 10));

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
    constexpr size_t NOTIFY_COUNT = sizeof(notifyIds) / sizeof(notifyIds[0]);

    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, NOTIFY_COUNT - 1);
    HRilNotification notifyId = notifyIds[index];

    struct ReportInfo report;
    report.error = error;
    report.notifyId = notifyId;
    report.type = HRIL_NOTIFICATION;

    switch (notifyId) {
        case HNOTI_NETWORK_CS_REG_STATUS_UPDATED:
        case HNOTI_NETWORK_PS_REG_STATUS_UPDATED: {
            HRilRegStatusInfo regStatus;
            regStatus.regType = static_cast<HRilRegType>(fdp.ConsumeIntegralInRange<int32_t>(1, 2));
            regStatus.regMsgType = static_cast<HRilRegMsgType>(fdp.ConsumeIntegralInRange<int32_t>(0, 1));
            regStatus.notifyMode = static_cast<HRilRegNotifyMode>(fdp.ConsumeIntegralInRange<int32_t>(0, 2));
            regStatus.regStatus = static_cast<HRilRegStatus>(fdp.ConsumeIntegralInRange<int32_t>(0, 5));
            regStatus.lacCode = fdp.ConsumeIntegralInRange<int32_t>(0, 65535);
            regStatus.cellId = fdp.ConsumeIntegralInRange<int32_t>(0, 268435455);
            regStatus.actType = static_cast<HRilRadioTech>(fdp.ConsumeIntegralInRange<int32_t>(0, 15));
            regStatus.isNrAvailable = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            regStatus.isEnDcAvailable = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            regStatus.isDcNrRestricted = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)&regStatus, sizeof(HRilRegStatusInfo));
            break;
        }
        case HNOTI_NETWORK_SIGNAL_STRENGTH_UPDATED: {
            HRilRssi rssi = {};
            rssi.gsmRssi.rxlev = fdp.ConsumeIntegralInRange<int32_t>(0, 99);
            rssi.gsmRssi.ber = fdp.ConsumeIntegralInRange<int32_t>(0, 7);
            rssi.lteRssi.rxlev = fdp.ConsumeIntegralInRange<int32_t>(0, 99);
            rssi.lteRssi.rsrp = fdp.ConsumeIntegralInRange<int32_t>(0, 97);
            rssi.lteRssi.rsrq = fdp.ConsumeIntegralInRange<int32_t>(0, 33);
            rssi.lteRssi.snr = fdp.ConsumeIntegralInRange<int32_t>(0, 251);
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)&rssi, sizeof(HRilRssi));
            break;
        }
        case HNOTI_NETWORK_TIME_UPDATED:
        case HNOTI_NETWORK_TIME_ZONE_UPDATED: {
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)TEST_TIME, strlen(TEST_TIME) + 1);
            break;
        }
        case HNOTI_NETWORK_IMS_REG_STATUS_UPDATED: {
            HRilImsRegStatusInfo imsReg;
            imsReg.notifyType = fdp.ConsumeIntegralInRange<int32_t>(0, 2);
            imsReg.regInfo = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            imsReg.extInfo = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)&imsReg, sizeof(HRilImsRegStatusInfo));
            break;
        }
        case HNOTI_NETWORK_PHY_CHNL_CFG_UPDATED: {
            HRilPhyChannelConfig phyCfg;
            phyCfg.cellConnStatus = static_cast<HRilCellConnectionStatus>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 2));
            phyCfg.ratType = static_cast<HRilRadioTech>(fdp.ConsumeIntegralInRange<int32_t>(0, 15));
            phyCfg.cellBandwidthDownlinkKhz = fdp.ConsumeIntegralInRange<int32_t>(0, 100000);
            phyCfg.cellBandwidthUplinkKhz = fdp.ConsumeIntegralInRange<int32_t>(0, 100000);
            phyCfg.freqRange = fdp.ConsumeIntegralInRange<int32_t>(0, 4);
            phyCfg.downlinkChannelNum = fdp.ConsumeIntegralInRange<int32_t>(0, 65535);
            phyCfg.uplinkChannelNum = fdp.ConsumeIntegralInRange<int32_t>(0, 65535);
            phyCfg.physicalCellId = fdp.ConsumeIntegralInRange<int32_t>(0, 503);
            phyCfg.contextIdNum = 0;
            phyCfg.contextIds = nullptr;
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)&phyCfg, sizeof(HRilPhyChannelConfig));
            break;
        }
        case HNOTI_NETWORK_CURRENT_CELL_UPDATED: {
            CurrentCellInfoVendor cellInfo;
            cellInfo.ratType = fdp.ConsumeIntegralInRange<int32_t>(0, 15);
            cellInfo.mcc = fdp.ConsumeIntegralInRange<int32_t>(0, 999);
            cellInfo.mnc = fdp.ConsumeIntegralInRange<int32_t>(0, 999);
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)&cellInfo, sizeof(CurrentCellInfoVendor));
            break;
        }
        case HNOTI_NETWORK_RRC_CONNECTION_STATE_UPDATED:
        case HNOTI_NETWORK_RESTRICTED_STATE_UPDATED: {
            int32_t state = fdp.ConsumeIntegralInRange<int32_t>(0, 3);
            HRilManager::GetInstance().OnNetworkReport(slotId, &report,
                (const uint8_t *)&state, sizeof(int32_t));
            break;
        }
        default:
            break;
    }
}
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}
