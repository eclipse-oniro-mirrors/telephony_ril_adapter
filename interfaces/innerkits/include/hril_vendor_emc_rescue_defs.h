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

#ifndef OHOS_RIL_VENDOR_EMC_RESCUE_DEFS_H
#define OHOS_RIL_VENDOR_EMC_RESCUE_DEFS_H

#include <stddef.h>

#include "hril_enum.h"
#include "hril_public_struct.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_EMC_RESCUE_COMM_DOMAIN_NUM 16
#define HRIL_EMC_RESCUE_SMS_STR_MAX_LEN 281

/**
 * @brief Emergency rescue mode switch information
 */
typedef struct {
    /**
    *  0: power off; 1: power on
    */
    uint32_t enable;
} HRilEmcRescueEnableInfo;

/**
 * @brief Enable emergency rescue member UE service information
 */
typedef struct {
    /**
    *  Enable control switch,
    *  0: Exit EmcRescue member UE service mode;
    *  1: Enter EmcRescue member UE service mode;
    */
    uint32_t enable;

    /** The ID of member UE. It is valid when enabled and invalid when disabled. */
    uint64_t ueId;
} HRilEmcRescueMberRoleEnableInfo;

/**
 * @brief Emergency rescue member UE mode report
 */
typedef struct {
    /**
    *  Emergency rescue member UE mode indication,
    *  0: modem works in cellular modem;
    *  1: modem works in emergency rescue member UE mode
    */
    uint32_t isD2d;
} HRilEmcRescueMberRoleIndInfo;

/**
 * @brief Emergency rescue network search switch
 */
typedef struct {
    /** 0:Turn off search emergency rescue net, 1:Turn on search emergency rescue net */
    uint32_t enable;
} HRilEmcRescueNetworkSearchEnableInfo;

/**
 * @brief Emergency rescue Communication Domain Network Information Structure
 */
typedef struct {
    /** Emergency resuce network id, value range: [0-0x7FFF] */
    int32_t networkId;

    /** Signal strength in the communication domain, value range: [-1128, -352], unit: 1/8dbm */
    int32_t rsrp;
} HRilEmcRescueCommDomainNetworkInfo;

/**
 * @brief Communication domain network information reported  by emergency rescue mode.
 */
typedef struct {
    /** Number of communication domains. Value range: [1, 16] */
    uint32_t num;

    /**
     * Communication domain network information. see HRilEmcRescueCommDomainNetworkInfo
     */
    HRilEmcRescueCommDomainNetworkInfo info[MAX_EMC_RESCUE_COMM_DOMAIN_NUM];
} HRilEmcRescueNetworkIndInfo;

/**
 * @brief Emergency rescue mode network member list information.
 */
typedef struct {
    /** The Id of management UE. Value range: [0x400000-0xFFFFF] */
    uint32_t remoteId;

    /** UE's own Id, value range: [0x400000-0xFFFFF] */
    uint32_t localId;
} HRilEmcRescueMemberIndInfo;

/**
 * @brief UE's signal quality reporting configuration.
 */
typedef struct {
    /** 
     * Signal quality reporting switch, If not configured, no reporting is performed.
     * 0: stop reporting,
     * 1: start reporting.
     */
    uint32_t enable;

    /** The reported RSRP change threshold ranges from 0 to 255, with a unit of 1/8 dBm. */
    uint32_t rsrpThreshold;

    /** 
     * The minimum reporting interval, ranging from 0 to 20 seconds.
     * 0 means reporting based on the actual measurement period
     * without controlling the interval.
     */
    uint32_t intervalThreshold;
} HRilEmcRescueCfgRsrpRptInfo;

/**
 * @brief The signal quality of the current manged UE.
 */
typedef struct {
    /** 
     * The current RSRP value of UE is in the range of [-1128, -352].
     * If invalid, report the minimum value (-32768). Unit: 1/8dBm
     */
    uint32_t rsrp;
} HRilEmcRescueRsrpIndInfo;

/**
 * @brief Report emergency rescue service status.
 */
typedef struct {
    /** Service status, 0: no service, 1: service available */
    uint32_t status;

    /** 
     * Emergency rescue network id.
     * For member UE, it indicates the communication domain it joins.range: [0-0x7FFF].
     * This value is invalid when there is no service.
     */
    uint32_t networkId; 
} HRilEmcRescueSrvStatusIndInfo;

/**
 * @brief Emergency resuce Voice Session Information Query.
 */
typedef struct {
    /** call state, same as cell phone call state */
    HRilCallState state;

    /** 1 or 2 */
    uint32_t callId;

    /** 0:MO, 1:MT */
    uint32_t isMt;

    /** Destination device ID, value range: [0x0-0xFFFFFFFF] */
    uint32_t remoteId;  
} HRilEmcRescueCall;

/**
 * @brief HangUp emergency rescue call.
 */
typedef struct {
    uint32_t callId;
} HRilEmcRescueHangUpInfo;

/**
 * @brief Answer emergency rescue call.
 */
typedef struct {
    uint32_t callId;
} HRilEmcRescueAnswerInfo;

typedef enum {
    HRIL_EMC_RESCUE_CALL_END_CAUSE_NORMAL_HANGUP = 0,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_RESOURCE_ALLOC_FAIL,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_NO_RESPONSE,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_REPLY_TIMEOUT,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_SESSION_SETUP_FAIL,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_SESSION_LOST,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_HIFI_EXCEPTION,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_HCALL_TIMEOUT,
    HRIL_EMC_RESCUE_CALL_END_CAUSE_UNKNOWN,
} HRilEmcRescueCallEndCause;

/**
 * @brief Emergency rescue Call End Indicator.
 */
typedef struct {
    uint32_t callId;

    /** Call error cause value */
    HRilEmcRescueCallEndCause cause;
} HRilEmcRescueCallEndInfo;

/**
 * @brief Emergency rescue message sending/reporting.
 */
typedef struct {
    uint32_t remoteId;

    /** Short message content. Hexadecimal string type, maximum 140 bytes */
    char smsStr[HRIL_EMC_RESCUE_SMS_STR_MAX_LEN];
} HRilEmcRescueSmsInfo;

typedef struct {
    /**
     * @brief Emergency rescue switch, trigger power on/off
     * 
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @param data HRilEmcRescueEnableInfo, for  datails, see {@link HRilEmcRescueEnableInfo}
     * @see ReqDataInfo | HRilEmcRescueEnableInfo
     */
    void (*EnableEmcRescue)(const ReqDataInfo *requestInfo, HRilEmcRescueEnableInfo *data);

    /**
     * @brief Enable emergency rescue service, switch modem between cellular mode and EmcRescue mode.
     * 
     * @param requestInfo Request data info, for datails, see {@link ReqDataInfo}
     * @param data HRilEmcRescueMberRoleEnableInfo, for  datails, see {@link HRilEmcRescueMberRoleEnableInfo}
     * @see ReqDataInfo | HRilEmcRescueMberRoleEnableInfo
     */
    void (*EnableEmcRescueMberRole)(const ReqDataInfo *requestInfo, HRilEmcRescueMberRoleEnableInfo *data);

    /**
     * @brief Enable and disable emergency rescue search network.
     * 
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @param data HRilEmcRescueNetworkSearchEnableInfo, for  datails, see {@link HRilEmcRescueNetworkSearchEnableInfo}
     * @see ReqDataInfo | HRilEmcRescueNetworkSearchEnableInfo
     */
    void (*EnableEmcRescueNetworkSearch)(const ReqDataInfo *requestInfo, HRilEmcRescueNetworkSearchEnableInfo *data);

    /**
     * @brief Member UE signal quality reporting configuration
     * 
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @param data HRilEmcRescueCfgRsrpRptInfo, for  datails, see {@link HRilEmcRescueCfgRsrpRptInfo}
     * @see ReqDataInfo | HRilEmcRescueCfgRsrpRptInfo
     */
    void (*CfgEmcRescueRsrpRpt)(const ReqDataInfo *requestInfo, HRilEmcRescueCfgRsrpRptInfo *data);

    /**
     * @brief Hang up emergency resuce call
     * 
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @param data HRilEmcRescueHangUpInfo, for  datails, see {@link HRilEmcRescueHangUpInfo}
     * @see ReqDataInfo | HRilEmcRescueHangUpInfo
     */
    void (*HangUpEmcRescueCall)(const ReqDataInfo *requestInfo, HRilEmcRescueHangUpInfo *data);

    /**
     * @brief Answer emergency resuce call
     * 
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @param data HRilEmcRescueAnswerInfo, for  datails, see {@link HRilEmcRescueAnswerInfo}
     * @see ReqDataInfo | HRilEmcRescueAnswerInfo
     */
    void (*AnswerEmcRescueCall)(const ReqDataInfo *requestInfo, HRilEmcRescueAnswerInfo *data);

    /**
     * @brief Answer emergency resuce call
     * 
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @param data HRilEmcRescueSmsInfo, for  datails, see {@link HRilEmcRescueSmsInfo}
     * @see ReqDataInfo | HRilEmcRescueSmsInfo
     */
    void (*SendEmcRescueSms)(const ReqDataInfo *requestInfo, HRilEmcRescueSmsInfo *data);

    /**
     * @brief Query emergency rescue voice session information
     *
     * The response para is a struct list of HRilEmcRescueCall, for
     * datails, see {@link HRilEmcRescueCall}
     *
     * @param requestInfo Request data info, for datails, see {@link
     * ReqDataInfo}
     * @see ReqDataInfo
     */
    void (*GetCurrentEmcRescueCalls)(const ReqDataInfo *requestInfo);

} HRilEmcRescueReq;

#ifdef __cplusplus
}
#endif
#endif // OHOS_RIL_VENDOR_EMC_RESCUE_DEFS_H