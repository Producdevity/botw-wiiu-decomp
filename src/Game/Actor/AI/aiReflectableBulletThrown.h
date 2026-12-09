// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ReflectableBulletThrown : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x48]{};
    gptr<be<f32>> mPower_d{};
    gptr<be<bool>> mIsShootByPlayer_d{};
    gptr<sead::Vector3f> mTargetDir_d{};
    gptr<const be<f32>> mReclectSpd_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReflectableBulletThrown, mPower_d, 0x68);
        BOTW_CHECK_OFFSET(ReflectableBulletThrown, mIsShootByPlayer_d, 0x6c);
        BOTW_CHECK_OFFSET(ReflectableBulletThrown, mTargetDir_d, 0x70);
        BOTW_CHECK_OFFSET(ReflectableBulletThrown, mReclectSpd_s, 0x74);
    }
};
BOTW_CHECK_SIZE(ReflectableBulletThrown, 0x78);

} // namespace uking::ai
