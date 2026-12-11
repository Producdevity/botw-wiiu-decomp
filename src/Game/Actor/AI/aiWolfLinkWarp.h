// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkWarp : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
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
    BOTW_PAD(0x44, 0x0c);
    be<f32> mTransitTimer0{};
    be<f32> mTransitTimer1{};
    be<f32> mTransitTimer2{};
    be<f32> mFailTimer0{};
    be<f32> mFailTimer1{};
    be<f32> mFailTimer2{};
    gptr<void> mActorExt68{};
    BOTW_PAD(0x6c, 0x08);
    be<u16> mFlags74{};
    u8 mPad76[2]{};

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
        BOTW_CHECK_OFFSET(WolfLinkWarp, mTransitTimer0, 0x50);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mFailTimer0, 0x5c);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mActorExt68, 0x68);
        BOTW_CHECK_OFFSET(WolfLinkWarp, mFlags74, 0x74);
    }
};
BOTW_CHECK_SIZE(WolfLinkWarp, 0x78);

} // namespace uking::ai
