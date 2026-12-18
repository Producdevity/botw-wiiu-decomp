// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalTurn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<f32>> mAnimPlayRate_s{};
    gptr<const be<f32>> mFinishAngleRange_s{};
    gptr<const be<f32>> mRotateAngleMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalTurn, mAnimPlayRate_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalTurn, mFinishAngleRange_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalTurn, mRotateAngleMax_s, 0x3c);
        BOTW_CHECK_OFFSET(AnimalTurn, mTargetPos_d, 0x40);
    }
};
BOTW_CHECK_SIZE(AnimalTurn, 0x44);

} // namespace uking::action
