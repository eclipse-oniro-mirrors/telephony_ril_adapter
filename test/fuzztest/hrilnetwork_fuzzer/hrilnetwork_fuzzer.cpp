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

#include "hrilnetwork_fuzzer.h"

#include "fuzz_common.h"
#include "hril_vendor_network_defs.h"

using namespace OHOS::Telephony;

namespace OHOS {
namespace {
constexpr size_t MAX_CHANNEL_ITEMS = 4;
constexpr size_t MAX_CONTEXT_IDS = 4;
constexpr size_t MAX_CELL_ITEMS = 4;
constexpr int32_t ITEM_NUM_OVERFLOW = 101;
constexpr int32_t MAX_RADIO_TECH = 15;
const HRilNotification NOTIFY_IDS[] = {
    HNOTI_NETWORK_CS_REG_STATUS_UPDATED,
    HNOTI_NETWORK_PS_REG_STATUS_UPDATED,
    HNOTI_NETWORK_SIGNAL_STRENGTH_UPDATED,
    HNOTI_NETWORK_TIME_UPDATED,
    HNOTI_NETWORK_TIME_ZONE_UPDATED,
    HNOTI_NETWORK_PHY_CHNL_CFG_UPDATED,
    HNOTI_NETWORK_CURRENT_CELL_UPDATED,
    HNOTI_NETWORK_RRC_CONNECTION_STATE_UPDATED,
    HNOTI_NETWORK_RESIDENT_NETWORK_UPDATED,
    HNOTI_NETWORK_RESTRICTED_STATE_UPDATED,
};

void ReportRaw(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    std::vector<uint8_t> payload = fdp.ConsumeRemainingBytes<uint8_t>();
    HRilManager::GetInstance().OnNetworkReport(slotId, &report, FuzzDataOrNull(payload), payload.size());
}

void ReportRegStatus(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    HRilRegStatusInfo regStatus = {};
    regStatus.regType = FuzzConsumeAs<HRilRegType>(fdp);
    regStatus.regMsgType = FuzzConsumeAs<HRilRegMsgType>(fdp);
    regStatus.notifyMode = FuzzConsumeAs<HRilRegNotifyMode>(fdp);
    regStatus.regStatus = FuzzConsumeAs<HRilRegStatus>(fdp);
    regStatus.lacCode = fdp.ConsumeIntegral<int32_t>();
    regStatus.cellId = fdp.ConsumeIntegral<int32_t>();
    regStatus.actType = FuzzConsumeAs<HRilRadioTech>(fdp);
    regStatus.isNrAvailable = fdp.ConsumeIntegral<int32_t>();
    regStatus.isEnDcAvailable = fdp.ConsumeIntegral<int32_t>();
    regStatus.isDcNrRestricted = fdp.ConsumeIntegral<int32_t>();
    HRilManager::GetInstance().OnNetworkReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&regStatus), sizeof(HRilRegStatusInfo));
}

void ReportSignal(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    HRilRssi rssi = {};
    fdp.ConsumeData(&rssi, sizeof(HRilRssi));
    HRilManager::GetInstance().OnNetworkReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&rssi), sizeof(HRilRssi));
}

void ReportText(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    std::string text = fdp.ConsumeRandomLengthString(FUZZ_MAX_TEXT_LEN);
    HRilManager::GetInstance().OnNetworkReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(text.c_str()), text.size() + 1);
}

void ReportPhyChannel(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    HRilChannelConfigList configList = {};
    size_t count = fdp.ConsumeIntegralInRange<size_t>(0, MAX_CHANNEL_ITEMS);
    std::vector<std::vector<int32_t>> contextIds(count);
    std::vector<HRilPhyChannelConfig> items(count);
    for (size_t i = 0; i < count; i++) {
        size_t idCount = fdp.ConsumeIntegralInRange<size_t>(0, MAX_CONTEXT_IDS);
        for (size_t j = 0; j < idCount; j++) {
            contextIds[i].push_back(fdp.ConsumeIntegral<int32_t>());
        }
        items[i].cellConnStatus = FuzzConsumeAs<HRilCellConnectionStatus>(fdp);
        items[i].ratType = FuzzConsumeAs<HRilRadioTech>(fdp);
        items[i].cellBandwidthDownlinkKhz = fdp.ConsumeIntegral<int32_t>();
        items[i].cellBandwidthUplinkKhz = fdp.ConsumeIntegral<int32_t>();
        items[i].freqRange = fdp.ConsumeIntegral<int32_t>();
        items[i].downlinkChannelNum = fdp.ConsumeIntegral<int32_t>();
        items[i].uplinkChannelNum = fdp.ConsumeIntegral<int32_t>();
        items[i].physicalCellId = fdp.ConsumeIntegral<int32_t>();
        items[i].contextIdNum = static_cast<int32_t>(idCount);
        items[i].contextIds = contextIds[i].data();
    }
    configList.itemNum = static_cast<int32_t>(count);
    configList.channelConfigs = items.data();
    if (fdp.ConsumeBool()) {
        // itemNum above ITEMNUM_MAX is rejected before the array is read.
        configList.itemNum = ITEM_NUM_OVERFLOW;
    }
    HRilManager::GetInstance().OnNetworkReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&configList), sizeof(HRilChannelConfigList));
}

void ReportCurrentCell(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    if (!fdp.ConsumeBool()) {
        ReportRaw(slotId, report, fdp);
        return;
    }
    size_t count = fdp.ConsumeIntegralInRange<size_t>(0, MAX_CELL_ITEMS);
    std::vector<CurrentCellInfoVendor> cells(count);
    for (auto &cell : cells) {
        fdp.ConsumeData(&cell, sizeof(CurrentCellInfoVendor));
        cell.ratType = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RADIO_TECH);
    }
    CurrentCellInfoList cellList = {};
    cellList.itemNum = static_cast<int32_t>(count);
    cellList.currentCellInfo = cells.data();
    HRilManager::GetInstance().OnNetworkReport(
        slotId, &report, reinterpret_cast<const uint8_t *>(&cellList), sizeof(CurrentCellInfoList));
}

void DispatchNetworkNotification(int32_t slotId, const ReportInfo &report, FuzzedDataProvider &fdp)
{
    switch (report.notifyId) {
        case HNOTI_NETWORK_CS_REG_STATUS_UPDATED:
        case HNOTI_NETWORK_PS_REG_STATUS_UPDATED:
            ReportRegStatus(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_SIGNAL_STRENGTH_UPDATED:
            ReportSignal(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_TIME_UPDATED:
        case HNOTI_NETWORK_TIME_ZONE_UPDATED:
        case HNOTI_NETWORK_RESIDENT_NETWORK_UPDATED:
            ReportText(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_PHY_CHNL_CFG_UPDATED:
            ReportPhyChannel(slotId, report, fdp);
            break;
        case HNOTI_NETWORK_CURRENT_CELL_UPDATED:
            ReportCurrentCell(slotId, report, fdp);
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
    DispatchNetworkNotification(slotId, report, fdp);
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
