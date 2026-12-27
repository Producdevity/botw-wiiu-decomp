// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DragonIceRoot : public ksys::act::ai::Ai {
  public:
    static DragonIceRoot* construct(DragonIceRoot* self, const InitArg* arg);
    static void destroy(DragonIceRoot* self, u32 flags);
    bool init_(sead::Heap* heap);
    void calc_();
    bool reenter_(ksys::act::ai::ActionBase* other);
    void loadParams_();

  protected:
    u8 mStatePad[0x14c]{};
    gptr<const be<s32>> mGrudgeBulletMaxNum_s{};
    gptr<const be<s32>> mGrudgeBulletMinInterval_s{};
    gptr<const be<s32>> mGrudgeSmokeTime_s{};
    gptr<const be<f32>> mGrudgeEventRail_pre1stSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_1stSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_pre2ndSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_2ndSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_pre3rdSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_3rdSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_preEndSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_EndSpeed_s{};
    gptr<const be<f32>> mGrudgeEventRail_ReturnSpeed_s{};
    gptr<const be<f32>> mGrudgeBulletRate_s{};
    sead::SafeString mGrudgeEventRail_Start_s{};
    sead::SafeString mGrudgeEventRail_pre1st_s{};
    sead::SafeString mGrudgeEventRail_1st_s{};
    sead::SafeString mGrudgeEventRail_pre2nd_s{};
    sead::SafeString mGrudgeEventRail_2nd_s{};
    sead::SafeString mGrudgeEventRail_pre3rd_s{};
    sead::SafeString mGrudgeEventRail_3rd_s{};
    sead::SafeString mGrudgeEventRail_preEnd_s{};
    sead::SafeString mGrudgeEventRail_End_s{};
    sead::SafeString mGrudgeEventRail_ReturnToSky_s{};
    sead::SafeString mGrudgeBulletActorName_s{};
    BOTW_PAD(0x1f8, 0x20);
    be<f32> mField218{};
    be<f32> mField21c{};
    be<f32> mField220{};
    be<f32> mField224{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeBulletMaxNum_s, 0x16c);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeBulletMinInterval_s, 0x170);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeSmokeTime_s, 0x174);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_pre1stSpeed_s, 0x178);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_1stSpeed_s, 0x17c);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_pre2ndSpeed_s, 0x180);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_2ndSpeed_s, 0x184);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_pre3rdSpeed_s, 0x188);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_3rdSpeed_s, 0x18c);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_preEndSpeed_s, 0x190);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_EndSpeed_s, 0x194);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_ReturnSpeed_s, 0x198);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeBulletRate_s, 0x19c);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_Start_s, 0x1a0);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_pre1st_s, 0x1a8);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_1st_s, 0x1b0);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_pre2nd_s, 0x1b8);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_2nd_s, 0x1c0);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_pre3rd_s, 0x1c8);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_3rd_s, 0x1d0);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_preEnd_s, 0x1d8);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_End_s, 0x1e0);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeEventRail_ReturnToSky_s, 0x1e8);
        BOTW_CHECK_OFFSET(DragonIceRoot, mGrudgeBulletActorName_s, 0x1f0);
        BOTW_CHECK_OFFSET(DragonIceRoot, mField218, 0x218);
        BOTW_CHECK_OFFSET(DragonIceRoot, mField21c, 0x21c);
        BOTW_CHECK_OFFSET(DragonIceRoot, mField220, 0x220);
        BOTW_CHECK_OFFSET(DragonIceRoot, mField224, 0x224);
    }
};
BOTW_CHECK_SIZE(DragonIceRoot, 0x228);

} // namespace uking::ai
