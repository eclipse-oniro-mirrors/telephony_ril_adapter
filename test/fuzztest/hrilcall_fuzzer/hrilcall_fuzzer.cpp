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

#include "hril_manager.h"
#include "hril_notification.h"
#include "hril_vendor_call_defs.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr int32_t SLOT_NUM = 2;
constexpr int32_t MAX_ERR_NUM = 10;
constexpr int32_t MAX_SRVCC_STATUS = 4;
constexpr int32_t MAX_SS_VALUE = 10;
constexpr int32_t MAX_SUPP_SVC_VALUE = 10;

void FuzzCallSsNotice(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilSsNoticeInfo ssNotice = {};
    ssNotice.serviceType = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SS_VALUE);
    ssNotice.requestType = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SS_VALUE);
    ssNotice.serviceClass = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SS_VALUE);
    ssNotice.result = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SS_VALUE);
    HRilManager::GetInstance().OnCallReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&ssNotice), sizeof(HRilSsNoticeInfo));
}

void FuzzCallSuppSvcNotify(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilSuppSvcNotification suppSvc = {};
    suppSvc.notificationType = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
    suppSvc.code = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SUPP_SVC_VALUE);
    suppSvc.index = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SUPP_SVC_VALUE);
    suppSvc.type = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SUPP_SVC_VALUE);
    suppSvc.number = nullptr;
    HRilManager::GetInstance().OnCallReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&suppSvc), sizeof(HRilSuppSvcNotification));
}

void DispatchCallNotification(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_CALL_STATE_UPDATED:
            HRilManager::GetInstance().OnCallReport(slotId, &report, nullptr, 0);
            break;
        case HNOTI_CALL_RINGBACK_VOICE_REPORT: {
            int32_t ringbackStatus = fdp.ConsumeIntegralInRange<int32_t>(0, 1);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&ringbackStatus), sizeof(int32_t));
            break;
        }
        case HNOTI_CALL_SRVCC_STATUS_REPORT: {
            HRilCallSrvccStatus srvccStatus = {};
            srvccStatus.status = fdp.ConsumeIntegralInRange<int32_t>(1, MAX_SRVCC_STATUS);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&srvccStatus), sizeof(HRilCallSrvccStatus));
            break;
        }
        case HNOTI_CALL_SS_REPORT:
            FuzzCallSsNotice(slotId, report, fdp);
            break;
        case HNOTI_CALL_RSRVCC_STATUS_REPORT: {
            int32_t rsrvccStatus = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SRVCC_STATUS);
            HRilManager::GetInstance().OnCallReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&rsrvccStatus), sizeof(int32_t));
            break;
        }
        case HNOTI_CALL_SUPP_SVC_NOTIFY:
            FuzzCallSuppSvcNotify(slotId, report, fdp);
            break;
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
        HNOTI_CALL_STATE_UPDATED,
        HNOTI_CALL_RINGBACK_VOICE_REPORT,
        HNOTI_CALL_SRVCC_STATUS_REPORT,
        HNOTI_CALL_SS_REPORT,
        HNOTI_CALL_RSRVCC_STATUS_REPORT,
        HNOTI_CALL_SUPP_SVC_NOTIFY
    };
    constexpr size_t notifyCount = sizeof(notifyIds) / sizeof(notifyIds[0]);
    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, notifyCount - 1);

    struct ReportInfo report = {};
    report.error = error;
    report.notifyId = notifyIds[index];
    report.type = HRIL_NOTIFICATION;
    DispatchCallNotification(slotId, report, fdp);
}
} // namespace
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}