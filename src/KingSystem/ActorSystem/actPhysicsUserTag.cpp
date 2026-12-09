// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

Actor* PhysicsUserTag::getActor(BaseProcAccessor* accessor, Actor* other_actor) const {
    if (!mActor)
        return nullptr;

#if BOTW_GUEST_LAYOUT
    if (mActor.get() != other_actor) {
        u32 mgr = *botw::guest_to_host<be<u32>>(0x1047c244u);
        if (!botw::abi::call<bool>(0x0378f2d4u, botw::guest_to_host<void>(mgr), mActor.get(),
                                   nullptr)) {
            return mActor;
        }
    }

    botw::GuestLocal<sead::SafeString> tag(sead::SafeString::fromGuestAddr(0x1027443cu));
    if (botw::abi::call<u32>(0x031f9e20u, accessor, mActor.get(), tag.ptr(), 2u) != 1u)
        return nullptr;
    return mActor;
#else
    (void)accessor;
    (void)other_actor;
    return mActor;
#endif
}

BOTW_EXPORT(0x0312aa50, &PhysicsUserTag::getActor);

} // namespace ksys::act
