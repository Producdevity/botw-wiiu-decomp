// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class UnarmedLargeAttack : public ksys::act::ai::Action {
  public:
    static void destroy(UnarmedLargeAttack* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x88];
};
BOTW_CHECK_SIZE(UnarmedLargeAttack, 0x98);

} // namespace uking::action
