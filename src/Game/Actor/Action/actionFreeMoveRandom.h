// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMoveRandom : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x64]{};
    gptr<const be<f32>> mRandVertical_s{};
    gptr<const be<f32>> mRandHorizontal_s{};
    gptr<const be<f32>> mRandSpeedMax_s{};
    gptr<const be<f32>> mRandSpeedMin_s{};
    gptr<const be<f32>> mTargetDistance_s{};
    gptr<const be<f32>> mHeightMax_s{};
    gptr<const be<f32>> mHeightMin_s{};
    gptr<const be<f32>> mMoveAreaRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMoveRandom, mRandVertical_s, 0x74);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mRandHorizontal_s, 0x78);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mRandSpeedMax_s, 0x7c);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mRandSpeedMin_s, 0x80);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mTargetDistance_s, 0x84);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mHeightMax_s, 0x88);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mHeightMin_s, 0x8c);
        BOTW_CHECK_OFFSET(FreeMoveRandom, mMoveAreaRadius_s, 0x90);
    }
};
BOTW_CHECK_SIZE(FreeMoveRandom, 0x94);

} // namespace uking::action
