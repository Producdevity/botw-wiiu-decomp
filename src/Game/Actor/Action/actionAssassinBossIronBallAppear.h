// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AssassinBossIronBallAppear : public ksys::act::ai::Action {
  public:
    static void destroy(AssassinBossIronBallAppear* self, u32 flags);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<f32>> mCreateDist_s{};
    gptr<const be<f32>> mBackDist_s{};
    gptr<const be<f32>> mTopOffsetY_s{};
    gptr<const be<f32>> mBaseOffsetY_s{};
    gptr<const be<f32>> mUDLimit_s{};
    sead::SafeString mIronBallPartsName_s{};
    sead::Buffer<u8> mIronBalls{};
    sead::Buffer<be<u8>> mSpawnedFlags{};
    be<s32> mSpawnCount{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mIronBallNum_s, 0x10);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mCreateDist_s, 0x14);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mBackDist_s, 0x18);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mTopOffsetY_s, 0x1c);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mBaseOffsetY_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mUDLimit_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mIronBallPartsName_s, 0x28);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mIronBalls, 0x30);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mSpawnedFlags, 0x38);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mSpawnCount, 0x40);
    }
};
BOTW_CHECK_SIZE(AssassinBossIronBallAppear, 0x44);

} // namespace uking::action
