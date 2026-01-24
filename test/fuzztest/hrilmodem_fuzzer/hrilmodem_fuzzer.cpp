/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>

#include "hril_vendor_modem_defs.h"
#include "hril_manager.h"
#include "hril_notification.h"
#include "system_ability_definition.h"

using namespace OHOS::Telephony;

namespace OHOS {
constexpr int32_t SLOT_NUM = 2;

void DoSomethingInterestingWithMyAPI(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return;
    }

    FuzzedDataProvider fdp(data, size);
    int32_t slotId = fdp.ConsumeIntegralInRange<int32_t>(0, SLOT_NUM - 1);
    HRilErrNumber error = static_cast<HRilErrNumber>(fdp.ConsumeIntegralInRange<int32_t>(0, 10));

    HRilNotification notifyIds[] = {
        HNOTI_MODEM_RADIO_STATE_UPDATED,
        HNOTI_MODEM_VOICE_TECH_UPDATED,
        HNOTI_MODEM_DSDS_MODE_UPDATED,
        HNOTI_MODEM_NCFG_FINISHED_RESULT,
        HNOTI_MODEM_RESTART_RILD_NV_MATCH
    };
    constexpr size_t NOTIFY_COUNT = sizeof(notifyIds) / sizeof(notifyIds[0]);

    size_t index = fdp.ConsumeIntegralInRange<size_t>(0, NOTIFY_COUNT - 1);
    HRilNotification notifyId = notifyIds[index];

    struct ReportInfo report;
    report.error = error;
    report.notifyId = notifyId;
    report.type = HRIL_NOTIFICATION;

    switch (notifyId) {
        case HNOTI_MODEM_RADIO_STATE_UPDATED: {
            int32_t radioState = fdp.ConsumeIntegralInRange<int32_t>(0, 2);
            HRilManager::GetInstance().OnModemReport(slotId, &report,
                (const uint8_t *)&radioState, sizeof(int32_t));
            break;
        }
        case HNOTI_MODEM_VOICE_TECH_UPDATED: {
            HRilVoiceRadioInfo voiceRadio;
            voiceRadio.srvStatus = static_cast<HRilSrvStatus>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 4));
            voiceRadio.srvDomain = static_cast<HRilSrvDomain>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 3));
            voiceRadio.roamStatus = static_cast<HRilRoamStatus>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 1));
            voiceRadio.simStatus = static_cast<HRilSimStatus>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 3));
            voiceRadio.lockStatus = static_cast<HRilSimLockStatus>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 2));
            voiceRadio.sysMode = static_cast<HRilSysMode>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 15));
            voiceRadio.sysModeName = nullptr;
            voiceRadio.actType = static_cast<HRilRadioTech>(
                fdp.ConsumeIntegralInRange<int32_t>(0, 15));
            voiceRadio.actName = nullptr;
            HRilManager::GetInstance().OnModemReport(slotId, &report,
                (const uint8_t *)&voiceRadio, sizeof(HRilVoiceRadioInfo));
            break;
        }
        case HNOTI_MODEM_DSDS_MODE_UPDATED:
        case HNOTI_MODEM_NCFG_FINISHED_RESULT:
        case HNOTI_MODEM_RESTART_RILD_NV_MATCH: {
            int32_t result = fdp.ConsumeIntegralInRange<int32_t>(0, 3);
            HRilManager::GetInstance().OnModemReport(slotId, &report,
                (const uint8_t *)&result, sizeof(int32_t));
            break;
        }
        default:
            break;
    }
}
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}
