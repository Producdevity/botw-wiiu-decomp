// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideLoopAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mLoopAttackTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<bool>> mIsFinishByAtHit_s{};
    gptr<const be<bool>> mIsNoRodAttack_s{};
    sead::SafeString mFinishAS_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideLoopAttack, mLoopAttackTime_s, 0x18);
        BOTW_CHECK_OFFSET(HorseRideLoopAttack, mWeaponIdx_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseRideLoopAttack, mIsFinishByAtHit_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRideLoopAttack, mIsNoRodAttack_s, 0x24);
        BOTW_CHECK_OFFSET(HorseRideLoopAttack, mFinishAS_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRideLoopAttack, mASName_s, 0x30);
    }
};
BOTW_CHECK_SIZE(HorseRideLoopAttack, 0x38);

} // namespace uking::action
