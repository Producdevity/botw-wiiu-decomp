// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingCharacterFreeFallDie : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x40);
    gptr<const be<f32>> mPosReduceRatioOnGround_s{};
    gptr<const be<f32>> mRotReduceRatioOnGround_s{};
    sead::SafeString mFallAS_s{};
    sead::SafeString mOnGroundAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallDie, mPosReduceRatioOnGround_s, 0x50);
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallDie, mRotReduceRatioOnGround_s, 0x54);
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallDie, mFallAS_s, 0x58);
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallDie, mOnGroundAS_s, 0x60);
    }
};
BOTW_CHECK_SIZE(FlyingCharacterFreeFallDie, 0x68);

} // namespace uking::action
