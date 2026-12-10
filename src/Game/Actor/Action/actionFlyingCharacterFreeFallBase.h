// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingCharacterFreeFallBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    gptr<const be<bool>> mIsControlRotation_s{};
    gptr<const be<bool>> mIsSetBackLastState_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallBase, mPosReduceRatio_s, 0x10);
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallBase, mRotReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallBase, mIsControlRotation_s, 0x18);
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallBase, mIsSetBackLastState_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(FlyingCharacterFreeFallBase, 0x20);

} // namespace uking::action
