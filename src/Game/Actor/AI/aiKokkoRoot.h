// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KokkoRoot : public ksys::act::ai::Ai {
  public:
    static KokkoRoot* construct(KokkoRoot* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x12c]{};
    gptr<const be<s32>> mStartSpecialAttackCount_s{};
    sead::SafeString mAvoidCountActorName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KokkoRoot, mStartSpecialAttackCount_s, 0x14c);
        BOTW_CHECK_OFFSET(KokkoRoot, mAvoidCountActorName_s, 0x150);
    }
};
BOTW_CHECK_SIZE(KokkoRoot, 0x158);

} // namespace uking::ai
