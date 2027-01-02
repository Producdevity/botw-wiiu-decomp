// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeamMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mShieldDamage_s{};
    gptr<const be<f32>> mForceExplodeFrame_s{};
    gptr<be<bool>> mIsReflectThrownBullet_a{};
    sead::Vector3f mDir{};
    be<f32> mSpeed{};
    gptr<void> mBody30{};
    gptr<void> mBody34{};
    gptr<void> mBody38{};
    be<u8> mFlag3c{};
    be<u8> mFlag3d{};
    be<u8> mFlag3e{};
    be<u8> mFlag3f{};
    be<f32> mTimer40{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeamMove, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(BeamMove, mShieldDamage_s, 0x14);
        BOTW_CHECK_OFFSET(BeamMove, mForceExplodeFrame_s, 0x18);
        BOTW_CHECK_OFFSET(BeamMove, mIsReflectThrownBullet_a, 0x1c);
        BOTW_CHECK_OFFSET(BeamMove, mDir, 0x20);
        BOTW_CHECK_OFFSET(BeamMove, mSpeed, 0x2c);
        BOTW_CHECK_OFFSET(BeamMove, mBody30, 0x30);
        BOTW_CHECK_OFFSET(BeamMove, mBody34, 0x34);
        BOTW_CHECK_OFFSET(BeamMove, mBody38, 0x38);
        BOTW_CHECK_OFFSET(BeamMove, mFlag3c, 0x3c);
        BOTW_CHECK_OFFSET(BeamMove, mFlag3d, 0x3d);
        BOTW_CHECK_OFFSET(BeamMove, mFlag3e, 0x3e);
        BOTW_CHECK_OFFSET(BeamMove, mFlag3f, 0x3f);
        BOTW_CHECK_OFFSET(BeamMove, mTimer40, 0x40);
    }
};
BOTW_CHECK_SIZE(BeamMove, 0x44);

} // namespace uking::action
