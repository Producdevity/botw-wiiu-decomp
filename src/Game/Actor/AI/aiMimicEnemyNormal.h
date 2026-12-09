// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MimicEnemyNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mPlayerForceFindDist_s{};
    gptr<const be<f32>> mRideHorseMaskPlayerFindDist_s{};
    gptr<be<bool>> mIsStartResetMimicry_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MimicEnemyNormal, mPlayerForceFindDist_s, 0x2a4);
        BOTW_CHECK_OFFSET(MimicEnemyNormal, mRideHorseMaskPlayerFindDist_s, 0x2a8);
        BOTW_CHECK_OFFSET(MimicEnemyNormal, mIsStartResetMimicry_a, 0x2ac);
    }
};
BOTW_CHECK_SIZE(MimicEnemyNormal, 0x2b0);

} // namespace uking::ai
