// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonBeamMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x34);
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};
    gptr<const sead::Vector3f> mPosOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeamMove, mAttackPower_m, 0x44);
        BOTW_CHECK_OFFSET(GanonBeamMove, mAttackPowerForPlayer_m, 0x48);
        BOTW_CHECK_OFFSET(GanonBeamMove, mPosOffset_m, 0x4c);
    }
};
BOTW_CHECK_SIZE(GanonBeamMove, 0x50);

} // namespace uking::action
