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

#include "hrildata_fuzzer.h"

#include "fuzz_common.h"
#include "hril_vendor_data_defs.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr size_t MAX_LINK_CAP_ITEMS = 2;
constexpr size_t MAX_PDP_ITEMS = 3;

struct PdpTextStorage {
    std::string type;
    std::string netPortName;
    std::string address;
    std::string dns;
    std::string dnsSec;
    std::string gateway;
    std::string pCscfPrimAddr;
    std::string pCscfSecAddr;
};
const HRilNotification NOTIFY_IDS[] = {
    HNOTI_DATA_PDP_CONTEXT_LIST_UPDATED,
    HNOTI_DATA_LINK_CAPABILITY_UPDATED,
    HNOTI_DATA_NETWORKSLICE_URSP_RPT,
    HNOTI_DATA_NETWORKSLICE_ALLOWED_NSSAI_RPT,
    HNOTI_DATA_NETWORKSLICE_EHPLMN_RPT,
};

void ReportRaw(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    std::vector<uint8_t> payload = fdp.ConsumeRemainingBytes<uint8_t>();
    HRilManager::GetInstance().OnDataReport(slotId, &report, FuzzDataOrNull(payload), payload.size());
}

void ReportLinkCapability(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    size_t count = fdp.ConsumeIntegralInRange<size_t>(1, MAX_LINK_CAP_ITEMS);
    std::vector<HRilDataLinkCapability> items(count);
    for (size_t i = 0; i < count; i++) {
        items[i].primaryDownlinkKbps = fdp.ConsumeIntegral<int32_t>();
        items[i].primaryUplinkKbps = fdp.ConsumeIntegral<int32_t>();
        items[i].secondaryDownlinkKbps = fdp.ConsumeIntegral<int32_t>();
        items[i].secondaryUplinkKbps = fdp.ConsumeIntegral<int32_t>();
    }
    HRilManager::GetInstance().OnDataReport(slotId, &report,
        reinterpret_cast<const uint8_t *>(items.data()), items.size() * sizeof(HRilDataLinkCapability));
}

void ReportPdpContextList(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    static const uint8_t emptyBuf = 0;
    size_t count = fdp.ConsumeIntegralInRange<size_t>(0, MAX_PDP_ITEMS);
    std::vector<PdpTextStorage> texts(count);
    std::vector<HRilDataCallResponse> items(count);
    for (size_t i = 0; i < count; i++) {
        texts[i].type = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].netPortName = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].address = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].dns = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].dnsSec = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].gateway = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].pCscfPrimAddr = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        texts[i].pCscfSecAddr = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
        items[i].reason = fdp.ConsumeIntegral<int32_t>();
        items[i].retryTime = fdp.ConsumeIntegral<int32_t>();
        items[i].cid = fdp.ConsumeIntegral<int32_t>();
        items[i].active = fdp.ConsumeIntegral<int32_t>();
        items[i].type = const_cast<char *>(texts[i].type.c_str());
        items[i].netPortName = const_cast<char *>(texts[i].netPortName.c_str());
        items[i].address = const_cast<char *>(texts[i].address.c_str());
        items[i].dns = const_cast<char *>(texts[i].dns.c_str());
        items[i].dnsSec = const_cast<char *>(texts[i].dnsSec.c_str());
        items[i].gateway = const_cast<char *>(texts[i].gateway.c_str());
        items[i].pCscfPrimAddr = const_cast<char *>(texts[i].pCscfPrimAddr.c_str());
        items[i].pCscfSecAddr = const_cast<char *>(texts[i].pCscfSecAddr.c_str());
        items[i].maxTransferUnit = fdp.ConsumeIntegral<int32_t>();
        items[i].pduSessionId = fdp.ConsumeIntegral<int32_t>();
    }
    const uint8_t *response = items.empty() ? &emptyBuf : reinterpret_cast<const uint8_t *>(items.data());
    HRilManager::GetInstance().OnDataReport(slotId, &report, response, items.size() * sizeof(HRilDataCallResponse));
}

void DispatchDataNotification(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_DATA_PDP_CONTEXT_LIST_UPDATED:
            ReportPdpContextList(slotId, report, fdp);
            break;
        case HNOTI_DATA_LINK_CAPABILITY_UPDATED:
            ReportLinkCapability(slotId, report, fdp);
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
    DispatchDataNotification(slotId, report, fdp);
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
