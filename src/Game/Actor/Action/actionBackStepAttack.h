// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackStepAttack : public ksys::act::ai::Action {
  public:
    static void destroy(BackStepAttack* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xac);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mMoveDist_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackStepAttack, mWeaponIdx_s, 0xbc);
        BOTW_CHECK_OFFSET(BackStepAttack, mMoveDist_s, 0xc0);
        BOTW_CHECK_OFFSET(BackStepAttack, mJustAvoidSideDist_s, 0xc4);
        BOTW_CHECK_OFFSET(BackStepAttack, mJustAvoidBackDist_s, 0xc8);
        BOTW_CHECK_OFFSET(BackStepAttack, mJustAvoidAngle_s, 0xcc);
    }
};
BOTW_CHECK_SIZE(BackStepAttack, 0xd0);

} // namespace uking::action
