// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRideChargeAttack : public ksys::act::ai::Ai {
  public:
    static HorseRideChargeAttack* construct(HorseRideChargeAttack* self, const InitArg* arg);

    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mUpperBodyASSlot_s{};
    gptr<const be<s32>> mLowerBodyASSlot_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mAttackableAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mPad34[0xc]{};
    using HitTarget = std::array<be<u32>, 4>;
    HitTarget mHitTarget{};
    u8 mIsHit{};
    u8 mPad51[0x17]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mUpperBodyASSlot_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mLowerBodyASSlot_s, 0x24);
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mAttackableAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mHitTarget, 0x40);
        BOTW_CHECK_OFFSET(HorseRideChargeAttack, mIsHit, 0x50);
    }
};
BOTW_CHECK_SIZE(HorseRideChargeAttack, 0x68);

} // namespace uking::ai
