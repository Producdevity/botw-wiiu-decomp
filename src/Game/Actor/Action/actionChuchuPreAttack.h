// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChuchuPreAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<s32>> mSubASSlot_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordS_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordL_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordS_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordL_s{};
    gptr<const be<f32>> mHitImpactForceSpearS_s{};
    gptr<const be<f32>> mHitImpactForceSpearL_s{};
    gptr<const be<f32>> mPosReduceRatioByDamage_s{};
    sead::SafeString mDamageAS_s{};
    sead::SafeString mSubAS_s{};
    sead::SafeString mLeaveSubAS_s{};
    sead::SafeString mDamageSubAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mSubASSlot_s, 0x8c);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mHitImpactForceSmallSwordS_s, 0x90);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mHitImpactForceSmallSwordL_s, 0x94);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mHitImpactForceLargeSwordS_s, 0x98);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mHitImpactForceLargeSwordL_s, 0x9c);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mHitImpactForceSpearS_s, 0xa0);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mHitImpactForceSpearL_s, 0xa4);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mPosReduceRatioByDamage_s, 0xa8);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mDamageAS_s, 0xac);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mSubAS_s, 0xb4);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mLeaveSubAS_s, 0xbc);
        BOTW_CHECK_OFFSET(ChuchuPreAttack, mDamageSubAS_s, 0xc4);
    }
};
BOTW_CHECK_SIZE(ChuchuPreAttack, 0xcc);

} // namespace uking::action
