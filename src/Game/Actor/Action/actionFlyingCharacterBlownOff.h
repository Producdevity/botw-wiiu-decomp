// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingCharacterBlownOff : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x40);
    gptr<const be<f32>> mPosReduceRatioOnGround_s{};
    gptr<const be<f32>> mRotReduceRatioOnGround_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRiseSpeed_s{};
    sead::SafeString mFallAS_s{};
    sead::SafeString mOnGroundAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingCharacterBlownOff, mPosReduceRatioOnGround_s, 0x50);
        BOTW_CHECK_OFFSET(FlyingCharacterBlownOff, mRotReduceRatioOnGround_s, 0x54);
        BOTW_CHECK_OFFSET(FlyingCharacterBlownOff, mSpeed_s, 0x58);
        BOTW_CHECK_OFFSET(FlyingCharacterBlownOff, mRiseSpeed_s, 0x5c);
        BOTW_CHECK_OFFSET(FlyingCharacterBlownOff, mFallAS_s, 0x60);
        BOTW_CHECK_OFFSET(FlyingCharacterBlownOff, mOnGroundAS_s, 0x68);
    }
};
BOTW_CHECK_SIZE(FlyingCharacterBlownOff, 0x70);

} // namespace uking::action
