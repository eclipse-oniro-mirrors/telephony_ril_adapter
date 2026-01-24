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

#include "hrilcall_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_vendor_call_defs.h"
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
        HNOTI_CALL_STATE_UPDATED,
        HNOTI_CALL_RINGBACK_VOICE_REPORT,
        HNOTI_CALL_SRVCC_STATUS_REPORT,
        HNOTI_CALL_SS_REPORT,
        HNOTI_CALL_RSRVCC_STATUS_REPORT,
        HNOTI_CALL_SUPP_SVC_NOTIFY
    };
    constexpr size_t NOTIFY_COUNT = sizeof(notifyIds) / sizeof(notifyIds[0]);

    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, NOTIFY_COUNT - 1);
    HRilNotification notifyId = notifyIds[index];

    struct ReportInfo report;
    report.error = error;
    report.notifyId = notifyId;
    report.type = HRIL_NOTIFICATION;

    switch (notifyId) {
        case HNOTI_CALL_STATE_UPDATED: {
            HRilManager::GetInstance().OnCallReport(slotId, &report, nullptr, 0);
            break;
        }
        case HNOTI_CALL_RINGBACK_VOICE_REPORT: {
            int32_t ringbackStatus = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                (const uint8_t *)&ringbackStatus, sizeof(int32_t));
            break;
        }
        case HNOTI_CALL_SRVCC_STATUS_REPORT: {
            HRilCallSrvccStatus srvccStatus;
            srvccStatus.status = fdp.ConsumeIntegralInRange<int32_t>(1, 4);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                (const uint8_t *)&srvccStatus, sizeof(HRilCallSrvccStatus));
            break;
        }
        case HNOTI_CALL_SS_REPORT: {
            HRilSsNoticeInfo ssNotice;
            ssNotice.serviceType = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            ssNotice.requestType = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            ssNotice.serviceClass = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            ssNotice.result = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                (const uint8_t *)&ssNotice, sizeof(HRilSsNoticeInfo));
            break;
        }
        case HNOTI_CALL_RSRVCC_STATUS_REPORT: {
            int32_t rsrvccStatus = fdp.ConsumeIntegralInRange<int32_t>(0, 4);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                (const uint8_t *)&rsrvccStatus, sizeof(int32_t));
            break;
        }
        case HNOTI_CALL_SUPP_SVC_NOTIFY: {
            HRilSuppSvcNotification suppSvc;
            suppSvc.notificationType = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            suppSvc.code = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            suppSvc.index = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            suppSvc.type = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            suppSvc.number = nullptr;
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                (const uint8_t *)&suppSvc, sizeof(HRilSuppSvcNotification));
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
