// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BokoblinNoise : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mMaxContinueNum_s{};
    gptr<const be<s32>> mEnterNoiseRate_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BokoblinNoise, mMaxContinueNum_s, 0x20);
        BOTW_CHECK_OFFSET(BokoblinNoise, mEnterNoiseRate_s, 0x24);
        BOTW_CHECK_OFFSET(BokoblinNoise, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(BokoblinNoise, 0x2c);

} // namespace uking::ai
