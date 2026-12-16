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

#include "fuzz_ril_callback.h"

#include <new>

#include "hril_manager.h"

namespace OHOS {
namespace Telephony {
namespace {
sptr<HDI::Ril::V1_5::IRilCallback> &GetFuzzRilCallbackSingleton()
{
    static sptr<HDI::Ril::V1_5::IRilCallback> callback(new (std::nothrow) FuzzRilCallback());
    return callback;
}

bool &GetFuzzRilCallbackState()
{
    static bool isRegistered = false;
    return isRegistered;
}
} // namespace

void InitFuzzRilCallback()
{
    auto &callback = GetFuzzRilCallbackSingleton();
    auto &isRegistered = GetFuzzRilCallbackState();
    if (!isRegistered && callback != nullptr) {
        HRilManager::GetInstance().SetRilCallback(callback);
        isRegistered = true;
    }
}

void SyncFuzzRilCallback(bool enableCallback)
{
    auto &isRegistered = GetFuzzRilCallbackState();
    if (enableCallback == isRegistered) {
        return;
    }
    if (enableCallback) {
        auto &callback = GetFuzzRilCallbackSingleton();
        if (callback != nullptr) {
            HRilManager::GetInstance().SetRilCallback(callback);
            isRegistered = true;
        }
    } else {
        HRilManager::GetInstance().SetRilCallback(nullptr);
        isRegistered = false;
    }
}

// Call
int32_t FuzzRilCallback::CallStateUpdated(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallRingbackVoiceNotice(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::RingbackVoice &ringbackVoice)
{
    (void)responseInfo;
    (void)ringbackVoice;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallSrvccStatusNotice(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::SrvccStatus &srvccStatus)
{
    (void)responseInfo;
    (void)srvccStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallUssdNotice(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::UssdNoticeInfo &ussdNoticeInfo)
{
    (void)responseInfo;
    (void)ussdNoticeInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallSsNotice(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::SsNoticeInfo &ssNoticeInfo)
{
    (void)responseInfo;
    (void)ssNoticeInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallEmergencyNotice(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::EmergencyInfoList &emergencyInfoList)
{
    (void)responseInfo;
    (void)emergencyInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallRsrvccStatusNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetEmergencyCallListResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetEmergencyCallListResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::EmergencyInfoList &emergencyInfoList)
{
    (void)responseInfo;
    (void)emergencyInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallListResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CallInfoList &callList)
{
    (void)responseInfo;
    (void)callList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallListResponseExt(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_4::CallInfoExtList &callList)
{
    (void)responseInfo;
    (void)callList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::DialResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::HangupResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::RejectResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::AnswerResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::HoldCallResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UnHoldCallResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SwitchCallResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetClipResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::GetClipResult &getClipResult)
{
    (void)responseInfo;
    (void)getClipResult;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetClipResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CombineConferenceResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SeparateConferenceResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CallSupplementResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallWaitingResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CallWaitResult &callWaitResult)
{
    (void)responseInfo;
    (void)callWaitResult;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetCallWaitingResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallTransferInfoResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::CallForwardQueryInfoList &cFQueryList)
{
    (void)responseInfo;
    (void)cFQueryList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetCallTransferInfoResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallRestrictionResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CallRestrictionResult &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetCallRestrictionResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetClirResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::GetClirResult &getClirResult)
{
    (void)responseInfo;
    (void)getClirResult;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetClirResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::StartDtmfResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendDtmfResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::StopDtmfResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallPreferenceModeResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t mode)
{
    (void)responseInfo;
    (void)mode;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetCallPreferenceModeResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetUssdResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetUssdResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t cusd)
{
    (void)responseInfo;
    (void)cusd;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetMuteResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetMuteResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t mute)
{
    (void)responseInfo;
    (void)mute;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCallFailReasonResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t callFail)
{
    (void)responseInfo;
    (void)callFail;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetBarringPasswordResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CloseUnFinishedUssdResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetVonrSwitchResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

// Data
int32_t FuzzRilCallback::PdpContextListUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::DataCallResultList &dataCallResultList)
{
    (void)responseInfo;
    (void)dataCallResultList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::DataLinkCapabilityUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::DataLinkCapability &dataLinkCapability)
{
    (void)responseInfo;
    (void)dataLinkCapability;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::ActivatePdpContextResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::SetupDataCallResultInfo &setupDataCallResultInfo)
{
    (void)responseInfo;
    (void)setupDataCallResultInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::DeactivatePdpContextResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetPdpContextListResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::DataCallResultList &dataCallResultList)
{
    (void)responseInfo;
    (void)dataCallResultList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetInitApnInfoResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetLinkBandwidthReportingRuleResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetLinkBandwidthInfoResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::DataLinkBandwidthInfo &dataLinkBandwidthInfo)
{
    (void)responseInfo;
    (void)dataLinkBandwidthInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetDataPermittedResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetLinkCapabilityResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::DataLinkCapability &dataLinkCapability)
{
    (void)responseInfo;
    (void)dataLinkCapability;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CleanAllConnectionsResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NcfgFinishedResult(const HDI::Ril::V1_3::RilRadioResponseInfo &responseInfo, int32_t state)
{
    (void)responseInfo;
    (void)state;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::RestartRildNvMatch(const HDI::Ril::V1_3::RilRadioResponseInfo &responseInfo, int32_t state)
{
    (void)responseInfo;
    (void)state;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkSliceUrspRpt(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_4::NetworkSliceUrspInfo &networkSliceUrspInfo)
{
    (void)responseInfo;
    (void)networkSliceUrspInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkSliceAllowedNssaiRpt(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_4::NetworkSliceAllowedNssaiInfo &networkSliceAllowedNssaiInfo)
{
    (void)responseInfo;
    (void)networkSliceAllowedNssaiInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkSliceEhplmnRpt(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_4::NetworkSliceEhplmnInfo &networkSliceEhplmnInfo)
{
    (void)responseInfo;
    (void)networkSliceEhplmnInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

// Modem
int32_t FuzzRilCallback::RadioStateUpdated(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t state)
{
    (void)responseInfo;
    (void)state;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::VoiceRadioTechUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::VoiceRadioTechnology &voiceRadioTechnology)
{
    (void)responseInfo;
    (void)voiceRadioTechnology;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::DsdsModeUpdated(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t mode)
{
    (void)responseInfo;
    (void)mode;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::ShutDownResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetRadioStateResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetRadioStateResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t state)
{
    (void)responseInfo;
    (void)state;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetImeiResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &imei)
{
    (void)responseInfo;
    (void)imei;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetImeiSvResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &imeiSv)
{
    (void)responseInfo;
    (void)imeiSv;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetMeidResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &meid)
{
    (void)responseInfo;
    (void)meid;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetVoiceRadioTechnologyResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::VoiceRadioTechnology &voiceRadioTechnology)
{
    (void)responseInfo;
    (void)voiceRadioTechnology;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetBasebandVersionResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &basebandVersion)
{
    (void)responseInfo;
    (void)basebandVersion;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

// Sim notice
int32_t FuzzRilCallback::SimStateUpdated(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkSessionEndNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkProactiveNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &response)
{
    (void)responseInfo;
    (void)response;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkAlphaNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &response)
{
    (void)responseInfo;
    (void)response;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkEventNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &response)
{
    (void)responseInfo;
    (void)response;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkCallSetupNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimRefreshNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimRadioProtocolUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::RadioProtocol &radioProtocol)
{
    (void)responseInfo;
    (void)radioProtocol;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

// Sim response
int32_t FuzzRilCallback::GetSimIOResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::IccIoResultInfo &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetSimStatusResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CardStatusInfo &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetSimCardStatusResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_3::SimCardStatusInfo &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetImsiResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &response)
{
    (void)responseInfo;
    (void)response;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetSimLockStatusResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t simLockStatus)
{
    (void)responseInfo;
    (void)simLockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetSimLockResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::ChangeSimPasswordResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UnlockPinResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UnlockPukResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UnlockPin2Response(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UnlockPuk2Response(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetActiveSimResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkSendTerminalResponseResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkSendEnvelopeResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkSendCallSetupRequestResultResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimStkIsReadyResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetRadioProtocolResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::RadioProtocol &radioProtocol)
{
    (void)responseInfo;
    (void)radioProtocol;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetRadioProtocolResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::RadioProtocol &radioProtocol)
{
    (void)responseInfo;
    (void)radioProtocol;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimOpenLogicalChannelResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::OpenLogicalChannelResponse &pOpenLogicalChannelResponse)
{
    (void)responseInfo;
    (void)pOpenLogicalChannelResponse;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimCloseLogicalChannelResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimTransmitApduLogicalChannelResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::IccIoResultInfo &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimTransmitApduBasicChannelResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::IccIoResultInfo &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SimAuthenticationResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::IccIoResultInfo &result)
{
    (void)responseInfo;
    (void)result;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UnlockSimLockResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::LockStatusResp &lockStatus)
{
    (void)responseInfo;
    (void)lockStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendSimMatchedOperatorInfoResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetPrimarySlotResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t primarySlot)
{
    (void)responseInfo;
    (void)primarySlot;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetPrimarySlotResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

// Network
int32_t FuzzRilCallback::NetworkCsRegStatusUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CsRegStatusInfo &csRegStatusInfo)
{
    (void)responseInfo;
    (void)csRegStatusInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkPsRegStatusUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::PsRegStatusInfo &psRegStatusInfo)
{
    (void)responseInfo;
    (void)psRegStatusInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SignalStrengthUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::Rssi &rssi)
{
    (void)responseInfo;
    (void)rssi;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkTimeZoneUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &timeZoneStr)
{
    (void)responseInfo;
    (void)timeZoneStr;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkTimeUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &timeStr)
{
    (void)responseInfo;
    (void)timeStr;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkPhyChnlCfgUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::ChannelConfigInfoList &channelConfigInfoList)
{
    (void)responseInfo;
    (void)channelConfigInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkCurrentCellUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::CellListCurrentInfo &cellListCurrentInfo)
{
    (void)responseInfo;
    (void)cellListCurrentInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkCurrentCellUpdated_1_1(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::CellListCurrentInfo_1_1 &cellListCurrentInfo)
{
    (void)responseInfo;
    (void)cellListCurrentInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NetworkCurrentCellUpdated_1_2(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_2::CellListCurrentInfo_1_2 &cellListCurrentInfo)
{
    (void)responseInfo;
    (void)cellListCurrentInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::ResidentNetworkUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const std::string &plmn)
{
    (void)responseInfo;
    (void)plmn;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetSignalStrengthResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::Rssi &rssi)
{
    (void)responseInfo;
    (void)rssi;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCsRegStatusResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CsRegStatusInfo &csRegStatusInfo)
{
    (void)responseInfo;
    (void)csRegStatusInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetPsRegStatusResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::PsRegStatusInfo &psRegStatusInfo)
{
    (void)responseInfo;
    (void)psRegStatusInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetOperatorInfoResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::OperatorInfo &operatorInfo)
{
    (void)responseInfo;
    (void)operatorInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetNetworkSearchInformationResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::AvailableNetworkList &availableNetworkList)
{
    (void)responseInfo;
    (void)availableNetworkList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetNetworkSelectionModeResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::SetNetworkModeInfo &setNetworkModeInfo)
{
    (void)responseInfo;
    (void)setNetworkModeInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetNetworkSelectionModeResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetNeighboringCellInfoListResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CellListNearbyInfo &cellInfoList)
{
    (void)responseInfo;
    (void)cellInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetNeighboringCellInfoListResponse_1_2(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_2::CellListNearbyInfo_1_2 &cellInfoList)
{
    (void)responseInfo;
    (void)cellInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCurrentCellInfoResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CellListCurrentInfo &cellInfoList)
{
    (void)responseInfo;
    (void)cellInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCurrentCellInfoResponse_1_1(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::CellListCurrentInfo_1_1 &cellListCurrentInfo)
{
    (void)responseInfo;
    (void)cellListCurrentInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCurrentCellInfoResponse_1_2(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_2::CellListCurrentInfo_1_2 &cellListCurrentInfo)
{
    (void)responseInfo;
    (void)cellListCurrentInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetPreferredNetworkResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetPreferredNetworkResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::PreferredNetworkTypeInfo &preferredNetworkTypeInfo)
{
    (void)responseInfo;
    (void)preferredNetworkTypeInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetPhysicalChannelConfigResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::ChannelConfigInfoList &channelConfigInfoList)
{
    (void)responseInfo;
    (void)channelConfigInfoList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetLocateUpdatesResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetNotificationFilterResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetDeviceStateResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetNrOptionModeResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetNrOptionModeResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t mode)
{
    (void)responseInfo;
    (void)mode;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetRrcConnectionStateResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t rrcConnectionState)
{
    (void)responseInfo;
    (void)rrcConnectionState;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetRrcConnectionStateUpdated(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t state)
{
    (void)responseInfo;
    (void)state;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetNrSsbIdResponse(
    const HDI::Ril::V1_2::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_2::NrCellSsbIds &nrCellSsbIds)
{
    (void)responseInfo;
    (void)nrCellSsbIds;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

// Sms
int32_t FuzzRilCallback::NewSmsNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::SmsMessageInfo &smsMessageInfo)
{
    (void)responseInfo;
    (void)smsMessageInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NewCdmaSmsNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::SmsMessageInfo &smsMessageInfo)
{
    (void)responseInfo;
    (void)smsMessageInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SmsStatusReportNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::SmsMessageInfo &smsMessageInfo)
{
    (void)responseInfo;
    (void)smsMessageInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NewSmsStoredOnSimNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t recordNumber, int32_t indicationType)
{
    (void)responseInfo;
    (void)recordNumber;
    (void)indicationType;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CBConfigNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::CBConfigReportInfo &cellBroadConfigReportInfo)
{
    (void)responseInfo;
    (void)cellBroadConfigReportInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendGsmSmsResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::SendSmsResultInfo &sendSmsResultInfo)
{
    (void)responseInfo;
    (void)sendSmsResultInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendCdmaSmsResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::SendSmsResultInfo &sendSmsResultInfo)
{
    (void)responseInfo;
    (void)sendSmsResultInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::AddSimMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::DelSimMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UpdateSimMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::AddCdmaSimMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::DelCdmaSimMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::UpdateCdmaSimMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetSmscAddrResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetSmscAddrResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::ServiceCenterAddress &serviceCenterAddress)
{
    (void)responseInfo;
    (void)serviceCenterAddress;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetCBConfigResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCBConfigResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const HDI::Ril::V1_1::CBConfigInfo &cellBroadcastInfo)
{
    (void)responseInfo;
    (void)cellBroadcastInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SetCdmaCBConfigResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::GetCdmaCBConfigResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::CdmaCBConfigInfo &cdmaCBConfigInfo)
{
    (void)responseInfo;
    (void)cdmaCBConfigInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendSmsMoreModeResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_1::SendSmsResultInfo &sendSmsResultInfo)
{
    (void)responseInfo;
    (void)sendSmsResultInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendSmsAckResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::CommonErrorResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EnableEmcRescueResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EnableEmcRescueNetworkSearchResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::StartEmcRescueServiceResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::ConfigEmcRescueRsrpReportResponse(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::SendEmcRescueMessageResponse(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueNetListNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_5::EmcRescueNetList &emcRescueNetList)
{
    (void)responseInfo;
    (void)emcRescueNetList;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueRsrpNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t rsrp)
{
    (void)responseInfo;
    (void)rsrp;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueNetStatusNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_5::EmcRescueNetStatus &emcRescueNetStatus)
{
    (void)responseInfo;
    (void)emcRescueNetStatus;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueNetGroupNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_5::EmcRescueNetGroup &emcRescueNetGroup)
{
    (void)responseInfo;
    (void)emcRescueNetGroup;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::NewEmcRescueMessageNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_5::EmcRescueMessage &emcRescueMessage)
{
    (void)responseInfo;
    (void)emcRescueMessage;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueStateNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, int32_t state)
{
    (void)responseInfo;
    (void)state;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueCellularDetectedNotify(
    const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo)
{
    (void)responseInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int32_t FuzzRilCallback::EmcRescueCallEndNotify(const HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
    const HDI::Ril::V1_5::EmcRescueCallEndInfo &emcRescueCallEndInfo)
{
    (void)responseInfo;
    (void)emcRescueCallEndInfo;
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    return 0;
}
} // namespace Telephony
} // namespace OHOS
