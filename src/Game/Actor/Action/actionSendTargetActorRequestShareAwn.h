// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SendTargetActorRequestShareAwn : public ksys::act::ai::Action {
  public:
    static SendTargetActorRequestShareAwn* construct(SendTargetActorRequestShareAwn* self,
                                                     const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x28);
};
BOTW_CHECK_SIZE(SendTargetActorRequestShareAwn, 0x38);

} // namespace uking::action
