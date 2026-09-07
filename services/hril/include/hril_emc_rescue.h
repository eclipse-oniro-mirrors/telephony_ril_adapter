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

#ifndef OHOS_HRIL_EMC_RESCUE_H
#define OHOS_HRIL_EMC_RESCUE_H

#include "hril_base.h"

namespace OHOS {
namespace Telephony {
class HRilEmcRescue : public HRilBase {
public:
    explicit HRilEmcRescue(int32_t slotId);
    virtual ~HRilEmcRescue();

    static bool IsInEmcRescueMode();
    void RegisterEmcRescueFuncs(const HRilEmcRescueReq *emcRescueFuncs);
    int32_t EnableEmcRescue(int32_t serialId, int32_t state);
    int32_t EnableEmcRescueNetworkSearch(int32_t serialId, int32_t state);
    int32_t StartEmcRescueService(int32_t serialId, int32_t ueId, int32_t state);
    int32_t ConfigEmcRescueRsrpReport(int32_t serialId, int32_t enable, int32_t chgThresh);
    int32_t SendEmcRescueMessage(int32_t serialId, int32_t remoteId, const std::string &message);
    int32_t GetCurrentEmcRescueCalls(int32_t serialId);
    int32_t AnswerEmcRescueCall(int32_t serialId);
    int32_t HangUpEmcRescueCall(int32_t serialId, int32_t gsmIndex);

    int32_t EnableEmcRescueResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t EnableEmcRescueNetworkSearchResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t StartEmcRescueServiceResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t ConfigEmcRescueRsrpReportResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t SendEmcRescueMessageResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t GetCurrentEmcRescueCallsResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t AnswerEmcRescueCallResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);
    int32_t HangUpEmcRescueCallResponse(int32_t requestNum, HDI::Ril::V1_1::RilRadioResponseInfo &responseInfo,
        const void *response, size_t responseLen);

    int32_t EmcRescueNetListNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueStateNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueRsrpNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueNetStatusNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueNetGroupNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t NewEmcRescueMessageNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueCallStateUpdated(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueCellularDetectedNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);
    int32_t EmcRescueCallEndNotify(
        int32_t notifyType, const HRilErrNumber error, const void *response, size_t responseLen);

private:
    inline static bool isEmcRescueMode_{ false };

    void AddHandlerToMap();
    void AddNotificationToMap();
    void BuildEmcRescueCallList(HDI::Ril::V1_4::CallInfoExtList &callInfoList,
        const void *response, size_t reesponseLen);
    bool IsValidEmcRescueCall(HRilEmcRescueCall *emcRescueCallInfo);

    const HRilEmcRescueReq *emcRescueFuncs_ = nullptr;
    uint32_t emcRescueCallId_ = 0;
};
} // namespace Telephony
} // namespace OHOS
#endif // OHOS_HRIL_EMC_RESCUE_H
