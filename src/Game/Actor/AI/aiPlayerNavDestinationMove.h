// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PlayerNavDestinationMove : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mTargetX_d{};
    gptr<be<f32>> mTargetY_d{};
    gptr<be<f32>> mTargetZ_d{};
    gptr<be<f32>> mStickValue_d{};
    gptr<void> mNavMeshCharacter{};
    u8 mStatePad[0x14]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerNavDestinationMove, mTargetX_d, 0x20);
        BOTW_CHECK_OFFSET(PlayerNavDestinationMove, mTargetY_d, 0x24);
        BOTW_CHECK_OFFSET(PlayerNavDestinationMove, mTargetZ_d, 0x28);
        BOTW_CHECK_OFFSET(PlayerNavDestinationMove, mStickValue_d, 0x2c);
        BOTW_CHECK_OFFSET(PlayerNavDestinationMove, mNavMeshCharacter, 0x30);
    }
};
BOTW_CHECK_SIZE(PlayerNavDestinationMove, 0x48);

} // namespace uking::ai
