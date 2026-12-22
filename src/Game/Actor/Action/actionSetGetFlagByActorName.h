// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetGetFlagByActorName : public ksys::act::ai::Action {
  public:
    static SetGetFlagByActorName* construct(SetGetFlagByActorName* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mActorName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SetGetFlagByActorName, mActorName_d, 0x10); }
};
BOTW_CHECK_SIZE(SetGetFlagByActorName, 0x18);

} // namespace uking::action
