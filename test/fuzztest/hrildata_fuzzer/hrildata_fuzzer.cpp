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

#include "hril_manager.h"
#include "hril_notification.h"
#include "hril_vendor_data_defs.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr int32_t SLOT_NUM = 2;
constexpr int32_t MAX_ERR_NUM = 10;
constexpr int32_t MAX_LINK_KBPS = 1000000;
constexpr int32_t MAX_SLICE_DATA = 100;

void DispatchDataNotification(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_DATA_LINK_CAPABILITY_UPDATED: {
            HRilDataLinkCapability linkCap = {};
            linkCap.primaryDownlinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_LINK_KBPS);
            linkCap.primaryUplinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_LINK_KBPS);
            linkCap.secondaryDownlinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_LINK_KBPS);
            linkCap.secondaryUplinkKbps = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_LINK_KBPS);
            HRilManager::GetInstance().OnDataReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&linkCap), sizeof(HRilDataLinkCapability));
            break;
        }
        case HNOTI_DATA_NETWORKSLICE_URSP_RPT:
        case HNOTI_DATA_NETWORKSLICE_ALLOWED_NSSAI_RPT:
        case HNOTI_DATA_NETWORKSLICE_EHPLMN_RPT: {
            int32_t sliceData = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SLICE_DATA);
            HRilManager::GetInstance().OnDataReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&sliceData), sizeof(int32_t));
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
        HNOTI_DATA_LINK_CAPABILITY_UPDATED,
        HNOTI_DATA_NETWORKSLICE_URSP_RPT,
        HNOTI_DATA_NETWORKSLICE_ALLOWED_NSSAI_RPT,
        HNOTI_DATA_NETWORKSLICE_EHPLMN_RPT
    };
    constexpr size_t notifyCount = sizeof(notifyIds) / sizeof(notifyIds[0]);
    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, notifyCount - 1);

    struct ReportInfo report = {};
    report.error = error;
    report.notifyId = notifyIds[index];
    report.type = HRIL_NOTIFICATION;
    DispatchDataNotification(slotId, report, fdp);
}
} // namespace
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}