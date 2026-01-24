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

#include "hrildata_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_vendor_data_defs.h"
#include "hril_manager.h"
#include "hril_notification.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
constexpr int32_t SLOT_NUM = 2;

void DoSomethingInterestingWithMyAPI(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return;
    }

    FuzzedDataProvider fdp(data, size);
    int32_t slotId = fdp.ConsumeIntegralInRange<int32_t>(0, SLOT_NUM - 1);
    HRilErrNumber error = static_cast<HRilErrNumber>(fdp.ConsumeIntegralInRange<int32_t>(0, 10));

    HRilNotification notifyIds[] = {
        HNOTI_DATA_LINK_CAPABILITY_UPDATED,
        HNOTI_DATA_NETWORKSLICE_URSP_RPT,
        HNOTI_DATA_NETWORKSLICE_ALLOWED_NSSAI_RPT,
        HNOTI_DATA_NETWORKSLICE_EHPLMN_RPT
    };
    constexpr size_t NOTIFY_COUNT = sizeof(notifyIds) / sizeof(notifyIds[0]);

    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, NOTIFY_COUNT - 1);
    HRilNotification notifyId = notifyIds[index];

    struct ReportInfo report;
    report.error = error;
    report.notifyId = notifyId;
    report.type = HRIL_NOTIFICATION;

    switch (notifyId) {
        case HNOTI_DATA_LINK_CAPABILITY_UPDATED: {
            HRilDataLinkCapability linkCap;
            linkCap.primaryDownlinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, 1000000);
            linkCap.primaryUplinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, 1000000);
            linkCap.secondaryDownlinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, 1000000);
            linkCap.secondaryUplinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, 1000000);
            HRilManager::GetInstance().OnDataReport(slotId, &report,
                (const uint8_t *)&linkCap, sizeof(HRilDataLinkCapability));
            break;
        }
        case HNOTI_DATA_NETWORKSLICE_URSP_RPT:
        case HNOTI_DATA_NETWORKSLICE_ALLOWED_NSSAI_RPT:
        case HNOTI_DATA_NETWORKSLICE_EHPLMN_RPT: {
            int32_t sliceData = fdp.ConsumeIntegralInRange<int32_t>(0, 100);
            HRilManager::GetInstance().OnDataReport(slotId, &report,
                (const uint8_t *)&sliceData, sizeof(int32_t));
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
