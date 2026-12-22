// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossMakeClone : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mRespawnFrame_s{};
    gptr<const be<f32>> mBackStepDistance_s{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossMakeClone, mRespawnFrame_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossMakeClone, mBackStepDistance_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossMakeClone, mPriestBossMetaAIUnit_a, 0x28);
    }
};
BOTW_CHECK_SIZE(PriestBossMakeClone, 0x2c);

} // namespace uking::ai
