// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonReleaseGrudgeForDemo : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<s32>> mReleaseTime_s{};
    gptr<const be<s32>> mHeadTransSmoothStartFrame_s{};
    gptr<const be<s32>> mHeadTransSmoothEndFrame_s{};
    gptr<const be<f32>> mHeadTransSmoothRate_s{};
    gptr<const be<f32>> mHeadTransSmoothSklRootRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonReleaseGrudgeForDemo, mReleaseTime_s, 0x80);
        BOTW_CHECK_OFFSET(DragonReleaseGrudgeForDemo, mHeadTransSmoothStartFrame_s, 0x84);
        BOTW_CHECK_OFFSET(DragonReleaseGrudgeForDemo, mHeadTransSmoothEndFrame_s, 0x88);
        BOTW_CHECK_OFFSET(DragonReleaseGrudgeForDemo, mHeadTransSmoothRate_s, 0x8c);
        BOTW_CHECK_OFFSET(DragonReleaseGrudgeForDemo, mHeadTransSmoothSklRootRate_s, 0x90);
    }
};
BOTW_CHECK_SIZE(DragonReleaseGrudgeForDemo, 0x94);

} // namespace uking::action
