// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class RumbleController : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    /// Pattern for a strength name ("Large", "Middle" or anything else for a small one).
    s32 getPattern_(const sead::SafeString& strength, bool continuous) const;
    /// Weakens the pattern with the distance to the player. Returns false if nothing is left of it.
    bool reducePatternByDistance_(be<s32>* pattern) const {
        return botw::abi::call<u32>(0x029d0d0cu, this, pattern) != 0u;
    }

    gptr<const be<f32>> mReduceDist_s;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RumbleController, mReduceDist_s, 0x14); }
};
BOTW_CHECK_SIZE(RumbleController, 0x18);

} // namespace uking::behavior
