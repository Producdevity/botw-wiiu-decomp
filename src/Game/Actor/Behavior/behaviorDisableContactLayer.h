// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class DisableContactLayer : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void enter();
    void leave();

  protected:
    gptr<const u8> mIgnoreContactPoint;
    sead::SafeString mLayerNameToDisable;
    /// Ignores the contact points of one layer.
    struct ContactFilter {
        gptr<const void> mVtable;
        be<u32> mLayer;
    };
    ContactFilter mContactFilter;
    be<u32> mLayerId;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DisableContactLayer, mIgnoreContactPoint, 0x14);
        BOTW_CHECK_OFFSET(DisableContactLayer, mLayerNameToDisable, 0x18);
        BOTW_CHECK_OFFSET(DisableContactLayer, mContactFilter, 0x20);
        BOTW_CHECK_OFFSET(DisableContactLayer, mLayerId, 0x28);
    }
};
BOTW_CHECK_SIZE(DisableContactLayer, 0x2c);

} // namespace uking::behavior
