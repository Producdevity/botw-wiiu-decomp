// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class EmitCreateDeleteEffect : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    sead::SafeString mKeyName;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EmitCreateDeleteEffect, mKeyName, 0x14); }
};
BOTW_CHECK_SIZE(EmitCreateDeleteEffect, 0x1c);

} // namespace uking::behavior
