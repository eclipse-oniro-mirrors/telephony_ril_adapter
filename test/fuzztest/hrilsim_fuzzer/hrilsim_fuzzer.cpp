/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "fuzz_common.h"
#include "hril_vendor_sim_defs.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
const HRilNotification NOTIFY_IDS[] = {
    HNOTI_SIM_STATUS_CHANGED,
    HNOTI_SIM_STK_SESSION_END_NOTIFY,
    HNOTI_SIM_STK_PROACTIVE_NOTIFY,
    HNOTI_SIM_STK_ALPHA_NOTIFY,
    HNOTI_SIM_STK_EVENT_NOTIFY,
    HNOTI_SIM_STK_CALL_SETUP_NOTIFY,
    HNOTI_SIM_REFRESH_NOTIFY,
    HNOTI_SIM_RADIO_PROTOCOL_UPDATED,
};

void ReportRaw(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    std::vector<uint8_t> payload = fdp.ConsumeRemainingBytes<uint8_t>();
    HRilManager::GetInstance().OnSimReport(slotId, &report, FuzzDataOrNull(payload), payload.size());
}

void ReportRadioProtocol(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    HRilRadioProtocol protocol = {};
    protocol.sessionId = fdp.ConsumeIntegral<int32_t>();
    protocol.phase = FuzzConsumeAs<HRilRadioProtocolPhase>(fdp);
    protocol.technology = fdp.ConsumeIntegral<int32_t>();
    protocol.modemId = fdp.ConsumeIntegral<int32_t>();
    protocol.status = FuzzConsumeAs<HRilRadioProtocolStatus>(fdp);
    HRilManager::GetInstance().OnSimReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&protocol), sizeof(HRilRadioProtocol));
}

void DoSomethingInterestingWithMyAPI(const uint8_t *data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    FuzzedDataProvider fdp(data, size);
    constexpr size_t notifyCount = sizeof(NOTIFY_IDS) / sizeof(NOTIFY_IDS[0]);
    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, notifyCount - 1);
    ReportInfo report = {};
    int32_t slotId = FuzzPrepareReport(fdp, report, NOTIFY_IDS[index]);
    if (report.notifyId == HNOTI_SIM_RADIO_PROTOCOL_UPDATED) {
        ReportRadioProtocol(slotId, report, fdp);
    } else {
        ReportRaw(slotId, report, fdp);
    }
}
} // namespace
} // namespace OHOS

extern "C" int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    OHOS::Telephony::InitFuzzRilCallback();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}
