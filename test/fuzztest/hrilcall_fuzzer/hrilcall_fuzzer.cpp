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

#include "hrilcall_fuzzer.h"

#include "fuzz_common.h"
#include "hril_vendor_call_defs.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr size_t MAX_ECC_ITEMS = 4;
const HRilNotification NOTIFY_IDS[] = {
    HNOTI_CALL_STATE_UPDATED,
    HNOTI_CALL_RINGBACK_VOICE_REPORT,
    HNOTI_CALL_SRVCC_STATUS_REPORT,
    HNOTI_CALL_SS_REPORT,
    HNOTI_CALL_RSRVCC_STATUS_REPORT,
    HNOTI_CALL_USSD_REPORT,
    HNOTI_CALL_EMERGENCY_NUMBER_REPORT,
    HNOTI_CALL_SUPP_SVC_NOTIFY,
};

void ReportRaw(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    std::vector<uint8_t> payload = fdp.ConsumeRemainingBytes<uint8_t>();
    HRilManager::GetInstance().OnCallReport(slotId, &report, FuzzDataOrNull(payload), payload.size());
}

void ReportSs(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    HRilSsNoticeInfo ssNotice = {};
    ssNotice.serviceType = fdp.ConsumeIntegral<int32_t>();
    ssNotice.requestType = fdp.ConsumeIntegral<int32_t>();
    ssNotice.serviceClass = fdp.ConsumeIntegral<int32_t>();
    ssNotice.result = fdp.ConsumeIntegral<int32_t>();
    HRilManager::GetInstance().OnCallReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&ssNotice), sizeof(HRilSsNoticeInfo));
}

void ReportUssd(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    HRilUssdNoticeInfo ussd = {};
    ussd.m = fdp.ConsumeIntegral<int32_t>();
    std::string message = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    ussd.str = fdp.ConsumeBool() ? const_cast<char *>(message.c_str()) : nullptr;
    HRilManager::GetInstance().OnCallReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&ussd), sizeof(HRilUssdNoticeInfo));
}

void ReportEmergency(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    size_t count = fdp.ConsumeIntegralInRange<size_t>(1, MAX_ECC_ITEMS);
    std::vector<std::string> eccNums(count);
    std::vector<std::string> mccs(count);
    std::vector<HRilEmergencyInfo> items(count);
    for (size_t i = 0; i < count; i++) {
        eccNums[i] = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        mccs[i] = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        items[i].index = fdp.ConsumeIntegral<int32_t>();
        items[i].total = fdp.ConsumeIntegral<int32_t>();
        items[i].eccNum = fdp.ConsumeBool() ? const_cast<char *>(eccNums[i].c_str()) : nullptr;
        items[i].category = fdp.ConsumeIntegral<int32_t>();
        items[i].simpresent = fdp.ConsumeIntegral<int32_t>();
        items[i].mcc = fdp.ConsumeBool() ? const_cast<char *>(mccs[i].c_str()) : nullptr;
        items[i].abnormalService = fdp.ConsumeIntegral<int32_t>();
    }
    HRilManager::GetInstance().OnCallReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(items.data()), items.size() * sizeof(HRilEmergencyInfo));
}

void DispatchCallNotification(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_CALL_SS_REPORT:
            ReportSs(slotId, report, fdp);
            break;
        case HNOTI_CALL_USSD_REPORT:
            ReportUssd(slotId, report, fdp);
            break;
        case HNOTI_CALL_EMERGENCY_NUMBER_REPORT:
            ReportEmergency(slotId, report, fdp);
            break;
        default:
            ReportRaw(slotId, report, fdp);
            break;
    }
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
    DispatchCallNotification(slotId, report, fdp);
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
