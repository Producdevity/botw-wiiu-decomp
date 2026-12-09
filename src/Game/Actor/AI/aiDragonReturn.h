// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DragonReturn : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotateRate_s{};
    gptr<const be<f32>> mChangeMoveHeight_s{};
    gptr<const be<f32>> mFinishHeight_s{};
    gptr<const be<f32>> mAngle_s{};
    gptr<const be<f32>> mAvoidStartDistance_s{};
    gptr<const be<f32>> mReturnStartFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonReturn, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(DragonReturn, mRotateRate_s, 0x24);
        BOTW_CHECK_OFFSET(DragonReturn, mChangeMoveHeight_s, 0x28);
        BOTW_CHECK_OFFSET(DragonReturn, mFinishHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(DragonReturn, mAngle_s, 0x30);
        BOTW_CHECK_OFFSET(DragonReturn, mAvoidStartDistance_s, 0x34);
        BOTW_CHECK_OFFSET(DragonReturn, mReturnStartFrame_s, 0x38);
    }
};
BOTW_CHECK_SIZE(DragonReturn, 0x3c);

} // namespace uking::ai
