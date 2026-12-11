// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GiantEarthReleaseAttack : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mStartHeight_s{};
    gptr<const be<f32>> mStartDistFromTarget_s{};
    gptr<be<f32>> mKeepDistFromGround_a{};
    gptr<be<bool>> mIsArrivedAtDestination_a{};
    gptr<sead::Vector3f> mDestinationPos_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantEarthReleaseAttack, mStartHeight_s, 0x4c);
        BOTW_CHECK_OFFSET(GiantEarthReleaseAttack, mStartDistFromTarget_s, 0x50);
        BOTW_CHECK_OFFSET(GiantEarthReleaseAttack, mKeepDistFromGround_a, 0x54);
        BOTW_CHECK_OFFSET(GiantEarthReleaseAttack, mIsArrivedAtDestination_a, 0x58);
        BOTW_CHECK_OFFSET(GiantEarthReleaseAttack, mDestinationPos_a, 0x5c);
    }
};
BOTW_CHECK_SIZE(GiantEarthReleaseAttack, 0x60);

} // namespace uking::ai
