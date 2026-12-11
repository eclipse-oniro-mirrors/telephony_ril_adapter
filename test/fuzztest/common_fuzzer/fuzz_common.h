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

#ifndef OHOS_FUZZ_COMMON_H
#define OHOS_FUZZ_COMMON_H

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <vector>

#include "fuzz_ril_callback.h"
#include "hril_manager.h"
#include "hril_notification.h"

namespace OHOS {
namespace Telephony {
constexpr int32_t FUZZ_MIN_SLOT_ID = -1;
constexpr int32_t FUZZ_MAX_SLOT_ID = 3;
constexpr int32_t FUZZ_MIN_ERR = -1;
constexpr uint8_t FUZZ_CALLBACK_MASK_MAX = 7;
constexpr size_t FUZZ_MAX_TEXT_LEN = 64;

inline const uint8_t *FuzzDataOrNull(const std::vector<uint8_t> &payload)
{
    return payload.empty() ? nullptr : payload.data();
}

template<typename T>
inline T FuzzConsumeAs(FuzzedDataProvider &fdp)
{
    return static_cast<T>(fdp.ConsumeIntegral<int32_t>());
}

// Fills the report header from the fuzz input and returns the slot id.
// The callback mock is switched on or off so both Notify branches are reachable.
inline int32_t FuzzPrepareReport(FuzzedDataProvider &fdp, ReportInfo &report, HRilNotification notifyId)
{
    int32_t slotId = fdp.ConsumeIntegralInRange<int32_t>(FUZZ_MIN_SLOT_ID, FUZZ_MAX_SLOT_ID);
    int32_t maxErrCode = static_cast<int32_t>(HRIL_ERR_HDF_IPC_FAILURE) + 1;
    report = {};
    report.error = static_cast<HRilErrNumber>(fdp.ConsumeIntegralInRange<int32_t>(FUZZ_MIN_ERR, maxErrCode));
    report.notifyId = notifyId;
    report.type = HRIL_NOTIFICATION;
    SyncFuzzRilCallback(fdp.ConsumeIntegralInRange<uint8_t>(0, FUZZ_CALLBACK_MASK_MAX) != 0);
    return slotId;
}
} // namespace Telephony
} // namespace OHOS
#endif // OHOS_FUZZ_COMMON_H
