// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class AddRigidBodyToWorld : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const u8> mResetMotionParam;
    sead::SafeString mBodyName;
    u8 mIsAdded;
    BOTW_PAD(0x21, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddRigidBodyToWorld, mResetMotionParam, 0x14);
        BOTW_CHECK_OFFSET(AddRigidBodyToWorld, mBodyName, 0x18);
        BOTW_CHECK_OFFSET(AddRigidBodyToWorld, mIsAdded, 0x20);
    }
};
BOTW_CHECK_SIZE(AddRigidBodyToWorld, 0x24);

} // namespace uking::behavior
