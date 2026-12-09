// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MagneStickRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mDefaultConnectionDistance_s{};
    gptr<const be<f32>> mCollideRadiusFactor_s{};
    gptr<const be<f32>> mCollideRadius_m{};
    gptr<const be<bool>> mJoinSystemGroup_m{};
    gptr<const be<bool>> mRegistFromBeginning_m{};
    gptr<const be<bool>> mIgnoreObstacle_m{};
    gptr<be<bool>> mIsTargetFixedAcceptor_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MagneStickRoot, mDefaultConnectionDistance_s, 0x24);
        BOTW_CHECK_OFFSET(MagneStickRoot, mCollideRadiusFactor_s, 0x28);
        BOTW_CHECK_OFFSET(MagneStickRoot, mCollideRadius_m, 0x2c);
        BOTW_CHECK_OFFSET(MagneStickRoot, mJoinSystemGroup_m, 0x30);
        BOTW_CHECK_OFFSET(MagneStickRoot, mRegistFromBeginning_m, 0x34);
        BOTW_CHECK_OFFSET(MagneStickRoot, mIgnoreObstacle_m, 0x38);
        BOTW_CHECK_OFFSET(MagneStickRoot, mIsTargetFixedAcceptor_a, 0x3c);
    }
};
BOTW_CHECK_SIZE(MagneStickRoot, 0x40);

} // namespace uking::ai
