// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonRotateGyro : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mSlerpRatio_s{};
    gptr<const be<bool>> mIsUseInstParamSlerpRatio_s{};
    gptr<const be<s32>> mInitDgnPriority_m{};
    gptr<const be<f32>> mGyroSlerpRatio_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mSlerpRatio_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mIsUseInstParamSlerpRatio_s, 0x14);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mInitDgnPriority_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mGyroSlerpRatio_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(DungeonRotateGyro, 0x20);

} // namespace uking::action
