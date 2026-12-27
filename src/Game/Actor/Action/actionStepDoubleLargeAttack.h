// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StepDoubleLargeAttack : public ksys::act::ai::Action {
  public:
    static void destroy(StepDoubleLargeAttack* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x7c];
};
BOTW_CHECK_SIZE(StepDoubleLargeAttack, 0x8c);

void enterStick(ksys::act::ai::Action* self, ksys::act::ai::InlineParamPack* params);
void calcStick(ksys::act::ai::Action* self);

} // namespace uking::action
