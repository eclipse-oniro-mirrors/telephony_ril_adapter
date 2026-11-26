/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#include "hril_emc_rescue.h"

#include "hril_notification.h"
#include "hril_request.h"
#include <securec.h>

namespace OHOS {
namespace Telephony {
const int VOICE_CALL = 0;
const int CS_DOMAIN = 0;
const int NOT_ONE_CONFERENCE_CALL = 0;
const int NORMAL_PHONE_NUMBER = 129;
const int CNAP_ALLOWED = 0;
const int MAX_VALID_CALL_ID = 2;
const int MIN_VALID_CALL_ID = 1;
const int STOP_EMC_RESCUE = 0;

HRilEmcRescue::HRilEmcRescue(int32_t slotId) : HRilBase(slotId)
{
    AddHandlerToMap();
    AddNotificationToMap();
    isInEmcRescueMode_ = false;
    emcRescueCallId_ = 0;
}

HRilEmcRescue::~HRilEmcRescue()
{
    emcRescueFuncs_ = nullptr;
}

void HRilEmcRescue::AddHandlerToMap()
{
    respMemberFuncMap_[HREQ_EMC_RESCUE_ENABLE_EMC_RESCUE] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) { return EnableEmcRescueResponse(requestNum, responseInfo, response, responseLen); };
    respMemberFuncMap_[HREQ_EMC_RESCUE_NETWORK_SEARCH_ENABLE] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) {
            return EnableEmcRescueNetworkSearchResponse(requestNum, responseInfo, response, responseLen);
        };
    respMemberFuncMap_[HREQ_EMC_RESCUE_MBER_ROLE_ENABLE] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) { return StartEmcRescueServiceResponse(requestNum, responseInfo, response, responseLen); };
    respMemberFuncMap_[HREQ_EMC_RESCUE_CFG_RSRP_RPT] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) {
            return ConfigEmcRescueRsrpReportResponse(requestNum, responseInfo, response, responseLen);
        };
    respMemberFuncMap_[HREQ_EMC_RESCUE_SEND_SMS] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) { return SendEmcRescueMessageResponse(requestNum, responseInfo, response, responseLen); };
    respMemberFuncMap_[HREQ_EMC_RESCUE_GET_CURRENT_CALLS] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) {
            return GetCurrentEmcRescueCallsResponse(requestNum, responseInfo, response, responseLen);
        };
    respMemberFuncMap_[HREQ_EMC_RESCUE_ANSWER] =
        [this](int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response,
        size_t responseLen) { return AnswerEmcRescueCallResponse(requestNum, responseInfo, response, responseLen); };
}

void HRilEmcRescue::AddNotificationToMap()
{
    // Notification
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_MBER_ROLE] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueStateNotify(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_NETWORK_INFO] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueNetListNotify(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_CELL_SCAN_INFO] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) {
            return EmcRescueCellularDetectedNotify(notifyType, error, response, responseLen);
        };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_MEMBER] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueNetGroupNotify(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_RSRP] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueRsrpNotify(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_SRV_STATUS] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueNetStatusNotify(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_CALL_STATE_CHANGED] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueCallStateUpdated(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_NEW_SMS] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return NewEmcRescueMessageNotify(notifyType, error, response, responseLen); };
    notiMemberFuncMap_[HNOTI_EMC_RESCUE_CALL_END] =
        [this](int32_t notifyType, HRilErrNumber error, const void *response,
        size_t responseLen) { return EmcRescueCallEndNotify(notifyType, error, response, responseLen); };
}

int32_t HRilEmcRescue::EnableEmcRescue(int32_t serialId, int32_t state)
{
    HRilEmcRescueEnableInfo enableInfo = {};
    enableInfo.enable = static_cast<uint32_t>(state);
    return RequestVendor(serialId, HREQ_EMC_RESCUE_ENABLE_EMC_RESCUE, emcRescueFuncs_,
        &HRilEmcRescueReq::EnableEmcRescue, &enableInfo);
}

int32_t HRilEmcRescue::EnableEmcRescueNetworkSearch(int32_t serialId, int32_t state)
{
    HRilEmcRescueNetworkSearchEnableInfo enableInfo = {};
    enableInfo.enable = static_cast<uint32_t>(state);
    return RequestVendor(serialId, HREQ_EMC_RESCUE_NETWORK_SEARCH_ENABLE, emcRescueFuncs_,
        &HRilEmcRescueReq::EnableEmcRescueNetworkSearch, &enableInfo);
}

int32_t HRilEmcRescue::StartEmcRescueService(int32_t serialId, int32_t ueId, int32_t state)
{
    HRilEmcRescueMberRoleEnableInfo enableInfo = {};
    if (state == STOP_EMC_RESCUE) {
        isEmcRescueMode_ = false;
    }
    enableInfo.enable = static_cast<uint32_t>(state);
    enableInfo.ueId = static_cast<uint64_t>(ueId);
    return RequestVendor(serialId, HREQ_EMC_RESCUE_MBER_ROLE_ENABLE, emcRescueFuncs_,
        &HRilEmcRescueReq::EnableEmcRescueMberRole, &enableInfo);
}

int32_t HRilEmcRescue::ConfigEmcRescueRsrpReport(int32_t slotId, int32_t serialId, int32_t enable, int32_t chgThresh)
{
    HRilEmcRescueCfgRsrpRptInfo cfgInfo = {};
    cfgInfo.enable = static_cast<uint32_t>(enable);
    cfgInfo.rsrpThreshold = static_cast<uint32_t>(chgThresh);
    cfgInfo.intervalThreshold = 0;
    return RequestVendor(serialId, HREQ_EMC_RESCUE_CFG_RSRP_RPT, emcRescueFuncs_,
        &HRilEmcRescueReq::CfgEmcRescueRsrpRpt, &cfgInfo);
}

int32_t HRilEmcRescue::SendEmcRescueMessage(
    int32_t slotId, int32_t serialId, int32_t remoteId, const std::string &message)
{
    HRilEmcRescueSmsInfo info = {};
    info.remoteId = static_cast<uint32_t>(remoteId);
    if (message.size() >= HRIL_EMC_RESCUE_SMS_STR_MAX_LEN) {
        return HRIL_ERR_MEMORY_FULL;
    }
    for (size_t i = 0; i < message.size(); i++) {
        info.smsStr[i] = message[i];
    }
    info.smsStr[message.size()] = '\0';
    return RequestVendor(serialId, HREQ_EMC_RESCUE_SEND_SMS, emcRescueFuncs_,
        &HRilEmcRescueReq::SendEmcRescueMessage, &info);
}

int32_t HRilEmcRescue::GetCurrentEmcRescueCalls(int32_t serialId)
{
    return RequestVendor(serialId, HREQ_EMC_RESCUE_GET_CURRENT_CALLS, emcRescueFuncs_,
        &HRilEmcRescueReq::GetCurrentEmcRescueCalls);
}

int32_t HRilEmcRescue::AnswerEmcRescueCall(int32_t serialId)
{
    HRilEmcRescueAnswerInfo answerInfo = {};
    answerInfo.callId = emcRescueCallId_;
    return RequestVendor(serialId, HREQ_EMC_RESCUE_ANSWER, emcRescueFuncs_,
        &HRilEmcRescueReq::AnswerEmcRescueCall, &answerInfo);
}

int32_t HRilEmcRescue::HangUpEmcRescueCall(int32_t serialId, int32_t gsmIndex)
{
    HRilEmcRescueHangUpInfo hangUpInfo = {};
    hangUpInfo.callId = static_cast<uint32_t>(gsmIndex);
    emcRescueCallId_ = 0;
    return RequestVendor(serialId, HREQ_EMC_RESCUE_HANGUP, emcRescueFuncs_,
        &HRilEmcRescueReq::HangUpEmcRescueCall, &hangUpInfo);
}

int32_t HRilEmcRescue::EnableEmcRescueResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    return Response(responseInfo, &HDI::Ril::V1_5::IRilCallback::EnableEmcRescueResponse);
}

int32_t HRilEmcRescue::EnableEmcRescueNetworkSearchResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    return Response(responseInfo, &HDI::Ril::V1_5::IRilCallback::EnableEmcRescueNetworkSearchResponse);
}

int32_t HRilEmcRescue::StartEmcRescueServiceResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    return Response(responseInfo, &HDI::Ril::V1_5::IRilCallback::StartEmcRescueServiceResponse);
}

int32_t HRilEmcRescue::ConfigEmcRescueRsrpReportResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    return Response(responseInfo, &HDI::Ril::V1_5::IRilCallback::ConfigEmcRescueRsrpReportResponse);
}

int32_t HRilEmcRescue::SendEmcRescueMessageResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    return Response(responseInfo, &HDI::Ril::V1_5::IRilCallback::SendEmcRescueMessageResponse);
}

int32_t HRilEmcRescue::GetCurrentEmcRescueCallsResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    if ((response == nullptr && responseLen != 0) || (responseLen % sizeof(HRilEmcRescueCall)) != 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    HDI::Ril::V1_4::CallInfoExtList callList = {};
    if (response != nullptr) {
        BuildEmcRescueCallList(callList, response, responseLen);
    }
    return Response(responseInfo, &HDI::Ril::V1_4::IRilCallback::CetCallListResponseExt, callList);
}

void HRilEmcRescue::BuildEmcRescueCallList(
    HDI::Ril::V1_4::CallInfoExtList &callInfoList, const void *response, size_t reesponseLen)
{
    size_t num = responseLen / sizeof(HRilEmcRescueCall);
    HDI::Ril::V1_4::CallInfoExt callInfoExt;
    for (size_t i = 0; i < num; i++) {
        HRilEmcRescueCall *emcRescueCallInfo = ((HRilEmcRescueCall *)(response) + i);
        std::string remoteId = std::to_string(emcRescueCallInfo.remoteId);
        const char* tempNumber = remoteId.c_str();
        if (IsValidEmcRescueCall(emcRescueCallInfo)) {
            callInfoExt.index = static_cast<int32_t>(emcRescueCallInfo->callId);
            emcRescueCallId_ = emcRescueCallInfo->callId;
            callInfoExt.dir = static_cast<int32_t>(emcRescueCallInfo->isMt);
            callInfoExt.state = emcRescueCallInfo->state;
            callInfoExt.mode = HRIL_CALL_VOICE;
            callInfoExt.mpty = NOT_ONE_CONFERENCE_CALL;
            callInfoExt.voiceDomain = CS_DOMAIN;
            callInfoExt.callType = VOICE_CALL;
            callInfoExt.number = tempNumber;
            callInfoExt.type = NORMAL_PHONE_NUMBER;
            callInfoExt.alpha = "";
            callInfoExt.namePresentation = CNAP_ALLOWED;
            callInfoList.calls.push_back(callInfoExt);
        } else {
            TELEPHONY_LOGE("BuildEmcRescueCallList: Invalid curPtr or callId");
            break;
        }
    }
    callInfoList.callSize = static_cast<int32_t>(callInfoList.calls.size());
}

int32_t HRilEmcRescue::AnswerEmcRescueCallResponse(
    int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo, const void *response, size_t responseLen)
{
    return Response(responseInfo, &HDI::Ril::V1_1::IRilCallback::AnswerResponse);
}

int32_t HRilEmcRescue::EmcRescueNetListNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueNetworkIndInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    const HRilEmcRescueNetworkIndInfo *networkInfo =
        reinterpret_cast<const HRilEmcRescueNetworkIndInfo *>(response);

    size_t actualLen = sizeof(uint32_t) + networkInfo->num * sizeof(HRilEmcRescueCommDomainNetworkInfo);
    if (responseLen < actualLen) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu, actualLen:%{public}zu",
            responseLen, actualLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    int32_t num = static_cast<int32_t>(networkInfo->num);
    HDI::Ril::V1_5::EmcRescueNetList emcRescueNetList = {};
    HDI::Ril::V1_5::EmcRescueNetInfo netInfo;
    emcRescueNetList.num = num;
    for (int i = 0; i < num; i++) {
        netInfo.networkId = networkInfo->info[i].networkId;
        netInfo.rsrp = networkInfo->info[i].rsrp;
        emcRescueNetList.netInfoList.push_back(netInfo);
    }
    return Notify(notifyType, error, &HDI::Ril::V1_5::IRilCallback::EmcRescueNetListNotify, emcRescueNetList);
}

int32_t HRilEmcRescue::EmcRescueRsrpNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueRsrpIndInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    const HRilEmcRescueRsrpIndInfo *rsrpInfo =
        reinterpret_cast<const HRilEmcRescueRsrpIndInfo *>(response);
    int32_t rsrp = rsrpInfo->rsrp;
    return Notify(notifyType, error,
        &HDI::Ril::V1_5::IRilCallback::EmcRescueRsrpNotify, rsrp);
}

int32_t HRilEmcRescue::EmcRescueNetStatusNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueSrvStatusIndInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    HDI::Ril::V1_5::EmcRescueNetStatus emcRescueNetStatus = {};
    const HRilEmcRescueSrvStatusIndInfo *hEmcRescueNetStatus =
        reinterpret_cast<const HRilEmcRescueSrvStatusIndInfo *>(response);
    emcRescueNetStatus.status = hEmcRescueNetStatus->status;
    emcRescueNetStatus.networkId = hEmcRescueNetStatus->networkId;
    return Notify(notifyType, error,
        &HDI::Ril::V1_5::IRilCallback::EmcRescueNetStatusNotify, emcRescueNetStatus);
}

int32_t HRilEmcRescue::EmcRescueNetGroupNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueMemberIndInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    HDI::Ril::V1_5::EmcRescueNetGroup emcRescueNetGroup = {};
    const HRilEmcRescueMemberIndInfo *hEmcRescueNetGroup =
        reinterpret_cast<const HRilEmcRescueMemberIndInfo *>(response);
    emcRescueNetGroup.remoteId = hEmcRescueNetGroup->remoteId;
    emcRescueNetGroup.localId = hEmcRescueNetGroup->localId;
    return Notify(notifyType, error,
        &HDI::Ril::V1_5::IRilCallback::EmcRescueNetGroupNotify, emcRescueNetGroup);
}

int32_t HRilEmcRescue::NewEmcRescueMessageNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueSmsInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    HDI::Ril::V1_5::EmcRescueMessage emcRescueMessage = {};
    const HRilEmcRescueSmsInfo *msgInfo =
        reinterpret_cast<const HRilEmcRescueSmsInfo *>(response);
    emcRescueMessage.remoteId = msgInfo->remoteId;
    emcRescueMessage.message.assign(msgInfo->smsStr);
    return Notify(notifyType, error,
        &HDI::Ril::V1_5::IRilCallback::NewEmcRescueMessageNotify, emcRescueMessage);
}

// HiD2D 来电提醒
int32_t HRilEmcRescue::EmcRescueCallStateUpdated(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    return Notify(notifyType, error, &HDI::Ril::V1_1::IRilCallback::CallStateUpdated);
}

int32_t HRilEmcRescue::EmcRescueStateNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueMberRoleIndInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    const HRilEmcRescueMberRoleIndInfo *info =
        reinterpret_cast<const HRilEmcRescueMberRoleIndInfo *>(response);
    isEmcRescueMode_ = info->isD2d;
    TELEPHONY_LOGI("EmcRescueStateNotify state:%{public}d", isEmcRescueMode_);
    return Notify(notifyType, error,
        &HDI::Ril::V1_5::IRilCallback::EmcRescueStateNotify, info->isD2d);
}

int32_t HRilEmcRescue::EmcRescueCellularDetectedNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    return Notify(notifyType, error, &HDI::Ril::V1_5::IRilCallback::EmcRescueCellularDetectedNotify);
}

int32_t HRilEmcRescue::EmcRescueCallEndNotify(
    int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen)
{
    if (response == nullptr || (responseLen % sizeof(HRilEmcRescueCallEndInfo)) != 0 ||
        responseLen <= 0) {
        TELEPHONY_LOGE("Invalid parameter, responseLen:%{public}zu", responseLen);
        return HRIL_ERR_INVALID_PARAMETER;
    }
    HDI::Ril::V1_5::EmcRescueCallEndInfo emcRescueCallEndInfo = {};
    const HRilEmcRescueCallEndInfo *hEmcRescueCallEndInfo =
        reinterpret_cast<const HRilEmcRescueCallEndInfo *>(response);
    emcRescueCallEndInfo.callId = hEmcRescueCallEndInfo->callId;
    emcRescueCallEndInfo.cause = static_cast<int32_t>(hEmcRescueCallEndInfo->cause);
    return Notify(notifyType, error,
        &HDI::Ril::V1_5::IRilCallback::EmcRescueCallEndNotify, emcRescueCallEndInfo);
}

void HRilEmcRescue::RegisterEmcRescueFuncs(const HRilEmcRescueReq *emcRescueFuncs)
{
    emcRescueFuncs_ = emcRescueFuncs;
}

bool HRilEmcRescue::IsInEmcRescueMode()
{
    return isEmcRescueMode_;
}

bool HRilEmcRescue::IsValidEmcRescueCall(HRilEmcRescueCall *emcRescueCallInfo)
{
    if (emcRescueCallInfo == nullptr) {
        return false;
    }
    if (emcRescueCallInfo->callId < MIN_VALID_CALL_ID || emcRescueCallInfo->callId > MAX_VALID_CALL_ID) {
        return false;
    }
    return true;
}
} // namespace Telephony
} // namespace OHOS
