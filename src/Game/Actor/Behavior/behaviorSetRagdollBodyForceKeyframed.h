// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SetRagdollBodyForceKeyframed : public ksys::act::ai::Behavior {
  public:
    static void destroy(SetRagdollBodyForceKeyframed* self, u32 flags);
    void enter();
    void leave();
    void loadParams();

  protected:
    sead::SafeString mBodyNames[2];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetRagdollBodyForceKeyframed, mBodyNames, 0x14);
    }
};
BOTW_CHECK_SIZE(SetRagdollBodyForceKeyframed, 0x24);

} // namespace uking::behavior
