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

#include "ril_emc_rescue_test.h"
#include "ril_test_util.h"

namespace OHOS {
namespace Telephony {
using namespace OHOS::HDI::Ril::V1_5;
using namespace testing::ext;
namespace {
sptr<OHOS::HDI::Ril::V1_5::IRil> g_rilInterface = nullptr;
}

void RilEmcRescueTest::SetUpTestCase()
{
    TELEPHONY_LOGI("----------RilEmcRescueTest gtest start ------------");
    RilTestUtil::GetInstance().Init();
    g_rilInterface = RilTestUtil::GetRilInterface();
}

void RilEmcRescueTest::TearDownTestCase() {}

void RilEmcRescueTest::SetUp() {}

void RilEmcRescueTest::TearDown() {}

/**
 * @tc.number   Telephony_DriverSystem_EnableEmcRescue_V1_0100
 * @tc.name     EnableEmcRescue
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_EnableEmcRescue_V1_0100, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_1));
    int32_t ret = g_rilInterface->EnableEmcRescue(SLOTID_1, RilTestUtil::GetSerialId(), 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_ENABLE_EMC_RESCUE));
}

/**
 * @tc.number   Telephony_DriverSystem_EnableEmcRescue_V1_0100
 * @tc.name     EnableEmcRescue
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_EnableEmcRescue_V1_0200, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_2));
    int32_t ret = g_rilInterface->EnableEmcRescue(SLOTID_2, RilTestUtil::GetSerialId(), 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_ENABLE_EMC_RESCUE));
}

/**
 * @tc.number   Telephony_DriverSystem_EnableEmcRescueNetworkSearch_V1_0100
 * @tc.name     EnableEmcRescueNetworkSearch
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_EnableEmcRescueNetworkSearch_V1_0100, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_1));
    int32_t ret = g_rilInterface->EnableEmcRescueNetworkSearch(SLOTID_1, RilTestUtil::GetSerialId(), 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_NETWORK_SEARCH_ENABLE));
}

/**
 * @tc.number   Telephony_DriverSystem_EnableEmcRescueNetworkSearch_V1_0200
 * @tc.name     Set radio state
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_EnableEmcRescueNetworkSearch_V1_0200, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_2));
    int32_t ret = g_rilInterface->EnableEmcRescueNetworkSearch(SLOTID_2, RilTestUtil::GetSerialId(), 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_NETWORK_SEARCH_ENABLE));
}

/**
 * @tc.number   Telephony_DriverSystem_StartEmcRescueService_V1_0100
 * @tc.name     StartEmcRescueService
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_StartEmcRescueService_V1_0100, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_1));
    int32_t ret = g_rilInterface->StartEmcRescueService(SLOTID_1, RilTestUtil::GetSerialId(), 0, 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_MBER_ROLE_ENABLE));
}

/**
 * @tc.number   Telephony_DriverSystem_StartEmcRescueService_V2_0100
 * @tc.name     StartEmcRescueService
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_StartEmcRescueService_V2_0100, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_2));
    int32_t ret = g_rilInterface->StartEmcRescueService(SLOTID_2, RilTestUtil::GetSerialId(), 0, 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_MBER_ROLE_ENABLE));
}

/**
 * @tc.number   Telephony_DriverSystem_ConfigEmcRescueRsrpReport_V1_0100
 * @tc.name     ConfigEmcRescueRsrpReport
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_ConfigEmcRescueRsrpReport_V1_0100, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_1));
    int32_t ret = g_rilInterface->ConfigEmcRescueRsrpReport(SLOTID_1, RilTestUtil::GetSerialId(), 0, 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_CFG_RSRP_RPT));
}

/**
 * @tc.number   Telephony_DriverSystem_ConfigEmcRescueRsrpReport_V1_0200
 * @tc.name     ConfigEmcRescueRsrpReport
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_ConfigEmcRescueRsrpReport_V1_0200, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_2));
    int32_t ret = g_rilInterface->ConfigEmcRescueRsrpReport(SLOTID_2, RilTestUtil::GetSerialId(), 0, 0);
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_CFG_RSRP_RPT));
}

/**
 * @tc.number   Telephony_DriverSystem_SendEmcRescueMessage_V1_0100
 * @tc.name     SendEmcRescueMessage
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_SendEmcRescueMessage_V1_0100, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_1));
    int32_t ret = g_rilInterface->SendEmcRescueMessage(SLOTID_1, RilTestUtil::GetSerialId(), 0, "test");
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_SEND_SMS));
}

/**
 * @tc.number   Telephony_DriverSystem_SendEmcRescueMessage_V1_0200
 * @tc.name     SendEmcRescueMessage
 * @tc.desc     Function test
 */
HWTEST_F(RilEmcRescueTest, Telephony_DriverSystem_SendEmcRescueMessage_V1_0200, Function | MediumTest | Level3)
{
    ASSERT_TRUE(RilTestUtil::IsReady(SLOTID_2));
    int32_t ret = g_rilInterface->SendEmcRescueMessage(SLOTID_2, RilTestUtil::GetSerialId(), 0, "test");
    RilTestUtil::WaitFor(WAIT_TIME_SECOND);
    EXPECT_EQ(SUCCESS, ret);
    ASSERT_TRUE(RilTestUtil::GetBoolResult(HdiId::HREQ_EMC_RESCUE_SEND_SMS));
}
} // namespace Telephony
} // namespace OHOS
