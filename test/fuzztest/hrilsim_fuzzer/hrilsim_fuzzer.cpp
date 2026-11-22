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

#include "hrilsim_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_manager.h"
#include "hril_notification.h"
#include "hril_vendor_sim_defs.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr int32_t SLOT_NUM = 2;
constexpr int32_t MAX_ERR_NUM = 10;
constexpr int32_t MAX_CALL_SETUP_TIMEOUT = 60;
constexpr int32_t MAX_SESSION_ID = 10;
constexpr int32_t MAX_PROTOCOL_PHASE = 3;
constexpr int32_t MAX_RADIO_TECH = 15;
constexpr int32_t MAX_MODEM_ID = 3;
constexpr int32_t MAX_PROTOCOL_STATUS = 2;
constexpr const char *TEST_CMD = "D0";

void FuzzSimRadioProtocol(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilRadioProtocol protocol = {
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_SESSION_ID),
        static_cast<HRilRadioProtocolPhase>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PROTOCOL_PHASE)),
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RADIO_TECH),
        fdp.ConsumeIntegralInRange<int32_t>(0, MAX_MODEM_ID),
        static_cast<HRilRadioProtocolStatus>(fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PROTOCOL_STATUS))
    };
    HRilManager::GetInstance().OnSimReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(&protocol), sizeof(HRilRadioProtocol));
}

void DispatchSimNotification(int32_t slotId, const struct ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_SIM_STATUS_CHANGED:
        case HNOTI_SIM_STK_SESSION_END_NOTIFY:
        case HNOTI_SIM_REFRESH_NOTIFY:
            HRilManager::GetInstance().OnSimReport(slotId, &report, nullptr, 0);
            break;
        case HNOTI_SIM_STK_ALPHA_NOTIFY:
        case HNOTI_SIM_STK_EVENT_NOTIFY: {
            const uint8_t *response = reinterpret_cast<const uint8_t *>(TEST_CMD);
            HRilManager::GetInstance().OnSimReport(slotId, &report, response, strlen(TEST_CMD));
            break;
        }
        case HNOTI_SIM_STK_CALL_SETUP_NOTIFY: {
            int32_t timeout = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CALL_SETUP_TIMEOUT);
            HRilManager::GetInstance().OnSimReport(slotId, &report,
                reinterpret_cast<const uint8_t *>(&timeout), sizeof(int32_t));
            break;
        }
        case HNOTI_SIM_RADIO_PROTOCOL_UPDATED:
            FuzzSimRadioProtocol(slotId, report, fdp);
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
        HNOTI_SIM_STATUS_CHANGED,
        HNOTI_SIM_STK_SESSION_END_NOTIFY,
        HNOTI_SIM_STK_ALPHA_NOTIFY,
        HNOTI_SIM_STK_EVENT_NOTIFY,
        HNOTI_SIM_STK_CALL_SETUP_NOTIFY,
        HNOTI_SIM_REFRESH_NOTIFY,
        HNOTI_SIM_RADIO_PROTOCOL_UPDATED
    };
    constexpr size_t notifyCount = sizeof(notifyIds) / sizeof(notifyIds[0]);
    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, notifyCount - 1);

    struct ReportInfo report = {};
    report.error = error;
    report.notifyId = notifyIds[index];
    report.type = HRIL_NOTIFICATION;
    DispatchSimNotification(slotId, report, fdp);
}
} // namespace
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}