// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RememberMesOneActorEnemyRoot : public ksys::act::ai::Ai {
  public:
    static RememberMesOneActorEnemyRoot* construct(RememberMesOneActorEnemyRoot* self,
                                                   const InitArg* arg);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    sead::SafeString mRememberKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RememberMesOneActorEnemyRoot, mRememberKey_s, 0x130);
    }
};
BOTW_CHECK_SIZE(RememberMesOneActorEnemyRoot, 0x138);

} // namespace uking::ai
