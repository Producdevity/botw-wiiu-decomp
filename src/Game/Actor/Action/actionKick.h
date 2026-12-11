// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Kick : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mPower_s{};
    gptr<const be<f32>> mUpRate_s{};
    gptr<const be<f32>> mDirAngle_s{};
    gptr<const be<f32>> mCanKickArea_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<u8> mHitSuccess{};
    BOTW_PAD(0x29, 0x3);
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Kick, mPower_s, 0x10);
        BOTW_CHECK_OFFSET(Kick, mUpRate_s, 0x14);
        BOTW_CHECK_OFFSET(Kick, mDirAngle_s, 0x18);
        BOTW_CHECK_OFFSET(Kick, mCanKickArea_s, 0x1c);
        BOTW_CHECK_OFFSET(Kick, mRotSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(Kick, mTargetActor_d, 0x24);
        BOTW_CHECK_OFFSET(Kick, mHitSuccess, 0x28);
        BOTW_CHECK_OFFSET(Kick, mState, 0x2c);
    }
};
BOTW_CHECK_SIZE(Kick, 0x30);

} // namespace uking::action
