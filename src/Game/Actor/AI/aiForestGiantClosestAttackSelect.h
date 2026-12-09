// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantClosestAttackSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mHipDropRate_s{};
    gptr<const be<s32>> mHipDropRateFar_s{};
    gptr<const be<f32>> mFarDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantClosestAttackSelect, mHipDropRate_s, 0x20);
        BOTW_CHECK_OFFSET(ForestGiantClosestAttackSelect, mHipDropRateFar_s, 0x24);
        BOTW_CHECK_OFFSET(ForestGiantClosestAttackSelect, mFarDist_s, 0x28);
    }
};
BOTW_CHECK_SIZE(ForestGiantClosestAttackSelect, 0x2c);

} // namespace uking::ai
