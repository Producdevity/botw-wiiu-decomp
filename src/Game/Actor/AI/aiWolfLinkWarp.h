// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkWarp : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mNumCalcPerFrame_s{};
    gptr<const be<s32>> mFramesUntilFail_s{};
    gptr<const be<f32>> mTransitFrames_s{};
    gptr<const be<f32>> mWarpFromPlayerOffset_s{};
    gptr<const be<f32>> mInitialAngle_s{};
    gptr<const be<f32>> mAreaSearchRadius_s{};
    gptr<const be<f32>> mAreaSearchCharacterRadius_s{};
    gptr<const be<f32>> mAreaThreshold_s{};
    gptr<be<s32>> mWarpType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkWarp, mNumCalcPerFrame_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mFramesUntilFail_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mTransitFrames_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mWarpFromPlayerOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mInitialAngle_s, 0x30);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mAreaSearchRadius_s, 0x34);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mAreaSearchCharacterRadius_s, 0x38);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mAreaThreshold_s, 0x3c);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mWarpType_d, 0x40);
    }
};
BOTW_CHECK_SIZE(WolfLinkWarp, 0x44);

} // namespace uking::ai
