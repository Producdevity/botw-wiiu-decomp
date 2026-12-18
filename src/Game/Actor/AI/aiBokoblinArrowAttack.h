// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BokoblinArrowAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool isChangeable() const;

    bool isFinished() const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mBackWalkStartDist_s{};
    gptr<const be<f32>> mBackWalkEndDist_s{};
    gptr<const be<f32>> mCliffCheckDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BokoblinArrowAttack, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(BokoblinArrowAttack, mBackWalkStartDist_s, 0x24);
        BOTW_CHECK_OFFSET(BokoblinArrowAttack, mBackWalkEndDist_s, 0x28);
        BOTW_CHECK_OFFSET(BokoblinArrowAttack, mCliffCheckDist_s, 0x2c);
        BOTW_CHECK_OFFSET(BokoblinArrowAttack, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(BokoblinArrowAttack, 0x34);

} // namespace uking::ai
