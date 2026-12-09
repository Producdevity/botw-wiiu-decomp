// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys::act {

class Actor;
class BaseProcAccessor;

class PhysicsUserTag {
  public:
    Actor* getActor(BaseProcAccessor* accessor, Actor* other_actor) const;

#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    gptr<Actor> mActor;
};
BOTW_CHECK_SIZE(PhysicsUserTag, 0x08);
BOTW_CHECK_OFFSET(PhysicsUserTag, mActor, 0x04);

} // namespace ksys::act
