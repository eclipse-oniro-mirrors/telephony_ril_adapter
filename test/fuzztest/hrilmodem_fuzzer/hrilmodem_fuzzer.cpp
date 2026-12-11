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

#include "hrilmodem_fuzzer.h"

#include "fuzz_common.h"
#include "hril_vendor_modem_defs.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
const HRilNotification NOTIFY_IDS[] = {
    HNOTI_MODEM_RADIO_STATE_UPDATED,
    HNOTI_MODEM_VOICE_TECH_UPDATED,
    HNOTI_MODEM_DSDS_MODE_UPDATED,
    HNOTI_MODEM_NCFG_FINISHED_RESULT,
    HNOTI_MODEM_RESTART_RILD_NV_MATCH,
};

void ReportRaw(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    std::vector<uint8_t> payload = fdp.ConsumeRemainingBytes<uint8_t>();
    HRilManager::GetInstance().OnModemReport(slotId, &report, FuzzDataOrNull(payload), payload.size());
}

void ReportVoiceTech(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    HRilVoiceRadioInfo voiceRadio = {};
    std::string sysModeName = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    std::string actName = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    voiceRadio.srvStatus = FuzzConsumeAs<HRilSrvStatus>(fdp);
    voiceRadio.srvDomain = FuzzConsumeAs<HRilSrvDomain>(fdp);
    voiceRadio.roamStatus = FuzzConsumeAs<HRilRoamStatus>(fdp);
    voiceRadio.simStatus = FuzzConsumeAs<HRilSimStatus>(fdp);
    voiceRadio.lockStatus = FuzzConsumeAs<HRilSimLockStatus>(fdp);
    voiceRadio.sysMode = FuzzConsumeAs<HRilSysMode>(fdp);
    voiceRadio.sysModeName = fdp.ConsumeBool() ? const_cast<char *>(sysModeName.c_str()) : nullptr;
    voiceRadio.actType = FuzzConsumeAs<HRilRadioTech>(fdp);
    voiceRadio.actName = fdp.ConsumeBool() ? const_cast<char *>(actName.c_str()) : nullptr;
    HRilManager::GetInstance().OnModemReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&voiceRadio), sizeof(HRilVoiceRadioInfo));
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
    if (report.notifyId == HNOTI_MODEM_VOICE_TECH_UPDATED) {
        ReportVoiceTech(slotId, report, fdp);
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
