// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyFortressChat : public ksys::act::ai::Ai {
  public:
    static EnemyFortressChat* construct(EnemyFortressChat* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mNextPer_s{};
    gptr<void> mRegistedActorUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFortressChat, mNextPer_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyFortressChat, mRegistedActorUnit_a, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyFortressChat, 0x28);

} // namespace uking::ai
