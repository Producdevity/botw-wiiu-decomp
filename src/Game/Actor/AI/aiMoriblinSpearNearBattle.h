// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoriblinSpearNearBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mBackWalkPer_s{};
    gptr<const be<s32>> mBackStepPer_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoriblinSpearNearBattle, mBackWalkPer_s, 0x20);
        BOTW_CHECK_OFFSET(MoriblinSpearNearBattle, mBackStepPer_s, 0x24);
        BOTW_CHECK_OFFSET(MoriblinSpearNearBattle, mNearDist_s, 0x28);
        BOTW_CHECK_OFFSET(MoriblinSpearNearBattle, mWeaponIdx_s, 0x2c);
        BOTW_CHECK_OFFSET(MoriblinSpearNearBattle, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(MoriblinSpearNearBattle, 0x34);

} // namespace uking::ai
