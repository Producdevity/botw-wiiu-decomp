// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FallAttack : public ksys::act::ai::Action {
  public:
    static FallAttack* construct(FallAttack* self, const InitArg* arg);
    bool isFinished() const;
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mJustAvoidDist_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mAtkBodyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FallAttack, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(FallAttack, mGravity_s, 0x14);
        BOTW_CHECK_OFFSET(FallAttack, mJustAvoidDist_s, 0x18);
        BOTW_CHECK_OFFSET(FallAttack, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(FallAttack, mAtkBodyName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(FallAttack, 0x2c);

} // namespace uking::action
