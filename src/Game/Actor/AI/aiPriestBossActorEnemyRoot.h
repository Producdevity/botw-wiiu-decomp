// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossActorEnemyRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossActorEnemyRoot* construct(PriestBossActorEnemyRoot* self, const InitArg* arg);

    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<bool>> mIsReactionOnDead_s{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossActorEnemyRoot, mIsReactionOnDead_s, 0x130);
        BOTW_CHECK_OFFSET(PriestBossActorEnemyRoot, mPriestBossMetaAIUnit_a, 0x134);
    }
};
BOTW_CHECK_SIZE(PriestBossActorEnemyRoot, 0x138);

} // namespace uking::ai
