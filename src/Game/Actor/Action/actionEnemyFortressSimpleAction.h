// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyFortressSimpleAction : public ksys::act::ai::Action {
  public:
    static EnemyFortressSimpleAction* construct(EnemyFortressSimpleAction* self,
                                                const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
    gptr<const be<s32>> mNoRequestTime_s{};
    gptr<void> mRegistedActorUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFortressSimpleAction, mNoRequestTime_s, 0x58);
        BOTW_CHECK_OFFSET(EnemyFortressSimpleAction, mRegistedActorUnit_a, 0x5c);
    }
};
BOTW_CHECK_SIZE(EnemyFortressSimpleAction, 0x60);

} // namespace uking::action
