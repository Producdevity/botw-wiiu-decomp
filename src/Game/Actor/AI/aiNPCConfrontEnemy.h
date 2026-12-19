// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCConfrontEnemy : public ksys::act::ai::Ai {
  public:
    static NPCConfrontEnemy* construct(NPCConfrontEnemy* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mReleaseDistance_s{};
    gptr<const be<f32>> mReleaseTime_s{};
    gptr<const be<f32>> mRewardDistance_s{};
    gptr<const be<f32>> mTerrorDistAfterPlayerRescue_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<bool>> mIsReturnFromDemo_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    gptr<const be<f32>> mTerritoryArea_m{};
    gptr<void> mNpcActor48{};
    be<u8> mFlag4c{};
    be<u8> mFlag4d{};
    be<u8> mFlag4e{};
    be<u8> mFlag4f{};
    be<u8> mFlag50{};
    BOTW_PAD(0x51, 0x3f);
    u8 mSub90[0x84]{};
    u8 mSub114[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mReleaseDistance_s, 0x20);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mReleaseTime_s, 0x24);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mRewardDistance_s, 0x28);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerrorDistAfterPlayerRescue_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerrorLevel_d, 0x30);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerrorLayer_d, 0x34);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mIsReturnFromDemo_d, 0x38);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTargetVel_d, 0x40);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerritoryArea_m, 0x44);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mNpcActor48, 0x48);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mFlag4c, 0x4c);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mFlag50, 0x50);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mSub90, 0x90);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mSub114, 0x114);
    }
};
BOTW_CHECK_SIZE(NPCConfrontEnemy, 0x118);

} // namespace uking::ai
