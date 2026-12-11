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

#include "hrilsms_fuzzer.h"

#include "fuzz_common.h"
#include "hril_vendor_sms_defs.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr size_t MAX_PDU_RAW_BYTES = 256;
constexpr size_t HEX_CHARS_PER_BYTE = 2;
constexpr uint8_t SMS_MODE_RAW = 0;
constexpr uint8_t SMS_MODE_RANDOM_TEXT = 1;
constexpr uint8_t SMS_MODE_HEX_PDU = 2;
constexpr uint8_t SMS_MODE_NULL_PDU = 3;
constexpr uint8_t SMS_MODE_COUNT = 4;
constexpr char HEX_CHARS[] = "0123456789ABCDEFabcdef";
constexpr size_t HEX_CHARS_COUNT = sizeof(HEX_CHARS) - 1;
const HRilNotification NOTIFY_IDS[] = {
    HNOTI_SMS_NEW_SMS,
    HNOTI_SMS_NEW_CDMA_SMS,
    HNOTI_SMS_STATUS_REPORT,
    HNOTI_SMS_NEW_SMS_STORED_ON_SIM,
    HNOTI_CB_CONFIG_REPORT,
    HNOTI_SMS_SIM_SMS_MEMORY_FULL,
};

// Builds a hex string of variable (even) length that the PDU converter accepts.
std::string BuildHexPdu(FuzzedDataProvider &fdp)
{
    size_t byteCount = fdp.ConsumeIntegralInRange<size_t>(1, MAX_PDU_RAW_BYTES);
    std::string hexPdu;
    hexPdu.reserve(byteCount * HEX_CHARS_PER_BYTE);
    for (size_t i = 0; i < byteCount; i++) {
        hexPdu.push_back(HEX_CHARS[fdp.ConsumeIntegralInRange<size_t>(0, HEX_CHARS_COUNT - 1)]);
        hexPdu.push_back(HEX_CHARS[fdp.ConsumeIntegralInRange<size_t>(0, HEX_CHARS_COUNT - 1)]);
    }
    return hexPdu;
}

void ReportRaw(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    std::vector<uint8_t> payload = fdp.ConsumeRemainingBytes<uint8_t>();
    HRilManager::GetInstance().OnSmsReport(slotId, &report, FuzzDataOrNull(payload), payload.size());
}

void ReportStatusReport(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    std::string hexPdu = BuildHexPdu(fdp);
    HRilManager::GetInstance().OnSmsReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(hexPdu.data()), hexPdu.size());
}

void ReportSmsResponse(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    uint8_t mode = fdp.ConsumeIntegralInRange<uint8_t>(0, SMS_MODE_COUNT - 1);
    if (mode == SMS_MODE_RAW) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    std::string pduText;
    if (mode == SMS_MODE_RANDOM_TEXT) {
        pduText = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    } else if (mode == SMS_MODE_HEX_PDU) {
        pduText = BuildHexPdu(fdp);
    }
    HRilSmsResponse smsResponse = {};
    smsResponse.msgRef = fdp.ConsumeIntegral<int32_t>();
    smsResponse.errCode = fdp.ConsumeIntegral<int32_t>();
    // SMS_MODE_NULL_PDU keeps the pdu pointer null to cover the missing-PDU branch.
    smsResponse.pdu = (mode == SMS_MODE_NULL_PDU) ? nullptr : const_cast<char *>(pduText.c_str());
    HRilManager::GetInstance().OnSmsReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&smsResponse), sizeof(HRilSmsResponse));
}

void ReportCbConfig(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    std::string dcs = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    std::string content = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    std::string pdu = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    HRilCBConfigReportInfo cbConfig = {};
    cbConfig.sn = fdp.ConsumeIntegral<int32_t>();
    cbConfig.mid = fdp.ConsumeIntegral<int32_t>();
    cbConfig.page = fdp.ConsumeIntegral<int32_t>();
    cbConfig.pages = fdp.ConsumeIntegral<int32_t>();
    cbConfig.dcs = fdp.ConsumeBool() ? const_cast<char *>(dcs.c_str()) : nullptr;
    cbConfig.data = fdp.ConsumeBool() ? const_cast<char *>(content.c_str()) : nullptr;
    cbConfig.pdu = fdp.ConsumeBool() ? const_cast<char *>(pdu.c_str()) : nullptr;
    // length always matches the buffer behind pdu so the hex conversion never over-reads.
    cbConfig.length = (cbConfig.pdu == nullptr) ? 0 : static_cast<int32_t>(pdu.size());
    HRilManager::GetInstance().OnSmsReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&cbConfig), sizeof(HRilCBConfigReportInfo));
}

void DispatchSmsNotification(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_SMS_NEW_SMS:
        case HNOTI_SMS_NEW_CDMA_SMS:
            ReportSmsResponse(slotId, report, fdp);
            break;
        case HNOTI_SMS_STATUS_REPORT:
            ReportStatusReport(slotId, report, fdp);
            break;
        case HNOTI_CB_CONFIG_REPORT:
            ReportCbConfig(slotId, report, fdp);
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
    DispatchSmsNotification(slotId, report, fdp);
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
