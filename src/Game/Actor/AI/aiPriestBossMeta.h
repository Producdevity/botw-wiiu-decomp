// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossMeta : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<be<s32>> mMetaAILife_a{};
    gptr<be<s32>> mMetaAIMaxLife_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossMeta, mMetaAILife_a, 0x20);
        BOTW_CHECK_OFFSET(PriestBossMeta, mMetaAIMaxLife_a, 0x24);
        BOTW_CHECK_OFFSET(PriestBossMeta, mPriestBossMetaAIUnit_a, 0x28);
    }
};
BOTW_CHECK_SIZE(PriestBossMeta, 0x2c);

} // namespace uking::ai
