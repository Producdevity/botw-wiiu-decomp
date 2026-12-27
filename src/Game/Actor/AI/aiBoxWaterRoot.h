// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BoxWaterRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<void> mWaterfallCylinder{};
    gptr<void> mWaterfallBox{};
    gptr<void> mWaterfallBoxSub{};
    gptr<void> mMainWater{};
    gptr<void> mWater{};
    u8 mPad34[0x8]{};
    gptr<const be<s32>> mWaterMaterial_m{};
    gptr<const be<f32>> mFlowSpeedFactor_m{};
    gptr<const be<f32>> mWaterfallRadius_m{};
    gptr<const be<f32>> mWaterfallLength_m{};
    gptr<const be<f32>> mWaterfallThickness_m{};
    gptr<const be<f32>> mWaterfallAngle_m{};
    gptr<const be<s32>> mSoundInDoorType_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallCylinder, 0x20);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallBox, 0x24);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallBoxSub, 0x28);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mMainWater, 0x2c);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWater, 0x30);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterMaterial_m, 0x3c);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mFlowSpeedFactor_m, 0x40);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallRadius_m, 0x44);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallLength_m, 0x48);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallThickness_m, 0x4c);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mWaterfallAngle_m, 0x50);
        BOTW_CHECK_OFFSET(BoxWaterRoot, mSoundInDoorType_m, 0x54);
    }
};
BOTW_CHECK_SIZE(BoxWaterRoot, 0x58);

} // namespace uking::ai
