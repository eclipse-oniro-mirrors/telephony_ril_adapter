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

#include "hrilsms_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_manager.h"
#include "hril_notification.h"
#include "hril_vendor_sms_defs.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr int32_t SLOT_NUM = 2;
constexpr int32_t MAX_ERR_NUM = 10;
constexpr int32_t MAX_MSG_REF = 255;
constexpr int32_t MAX_SMS_ERR_CODE = 100;
constexpr int32_t MAX_RECORD_NUM = 255;
constexpr int32_t MAX_CB_ID = 65535;
constexpr int32_t MAX_CB_PAGE = 15;
constexpr int32_t MAX_CB_LENGTH = 2;
constexpr const char *TEST_PDU = "00";

void FuzzCbConfigReport(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilCBConfigReportInfo cbConfig = {
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CB_ID),
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CB_ID),
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CB_PAGE),
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CB_PAGE),
        const_cast<char *>(TEST_PDU),
        const_cast<char *>(TEST_PDU),
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CB_LENGTH),
        const_cast<char *>(TEST_PDU)
    };
    HRilManager::GetInstance().OnSmsReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&cbConfig), sizeof(HRilCBConfigReportInfo));
}

void DispatchSmsNotification(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_SMS_NEW_CDMA_SMS: {
            HRilSmsResponse smsResponse = {
                fdp.ConsumeIntegralInRange<int32_t>(0, MAX_MSG_REF),
                const_cast<char *>(TEST_PDU),
                fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SMS_ERR_CODE)
            };
            HRilManager::GetInstance().OnSmsReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&smsResponse), sizeof(HRilSmsResponse));
            break;
        }
        case HNOTI_SMS_STATUS_REPORT:
            HRilManager::GetInstance().OnSmsReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(TEST_PDU), strlen(TEST_PDU));
            break;
        case HNOTI_SMS_NEW_SMS_STORED_ON_SIM: {
            int32_t recordNumber = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RECORD_NUM);
            HRilManager::GetInstance().OnSmsReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&recordNumber), sizeof(int32_t));
            break;
        }
        case HNOTI_CB_CONFIG_REPORT:
            FuzzCbConfigReport(slotId, report, fdp);
            break;
        case HNOTI_SMS_SIM_SMS_MEMORY_FULL:
            HRilManager::GetInstance().OnSmsReport(slotId, &report, nullptr, 0);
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
        HNOTI_SMS_NEW_CDMA_SMS,
        HNOTI_SMS_STATUS_REPORT,
        HNOTI_SMS_NEW_SMS_STORED_ON_SIM,
        HNOTI_CB_CONFIG_REPORT,
        HNOTI_SMS_SIM_SMS_MEMORY_FULL
    };
    constexpr size_t notifyCount = sizeof(notifyIds) / sizeof(notifyIds[0]);
    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, notifyCount - 1);

    struct ReportInfo report = {};
    report.error = error;
    report.notifyId = notifyIds[index];
    report.type = HRIL_NOTIFICATION;
    DispatchSmsNotification(slotId, report, fdp);
}
} // namespace
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}