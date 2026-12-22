// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorTargetFindSpreadToTag.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::behavior {

TargetFindSpreadToTag* TargetFindSpreadToTag::construct(TargetFindSpreadToTag* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<TargetFindSpreadToTag*>(action::detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x030ff6a0u, self, arg);
    action::detail::setVtable(self, 0x10, 0x10183f44u);
    action::detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    action::detail::writeGuestPtr(self, 0x18, 0x10263910u);

    const u32 actor_raw = action::detail::readField<u32>(self, 0x0);
    action::detail::writeGuestPtr(self, 0x1c, actor_raw + 0x3d4u);
    action::detail::writeField<u32>(self, 0x20, 0x08000006u);
    action::detail::writeField<u8>(self, 0x24, 0u);
    action::detail::setVtable(self, 0x28, 0x10183f04u);
    action::detail::setVtable(self, 0x28, 0x10183f1cu);

    botw::abi::call<void>(0x0378dca0u, action::detail::addOffset(self, 0x2c));
    botw::abi::call<void>(0x0378dca0u, action::detail::addOffset(self, 0x38));
    action::detail::writeField<u32>(self, 0x44, 0x7fffffffu);
    action::detail::writeField<u32>(self, 0x48, 0u);
    action::detail::writeField<u32>(self, 0x4c, action::detail::readGlobal<u32>(0x10549dd0u));
    action::detail::writeField<u32>(self, 0x50, action::detail::readGlobal<u32>(0x10549dd4u));
    action::detail::writeField<u32>(self, 0x54, action::detail::readGlobal<u32>(0x10549dd8u));
    action::detail::writeField<u8>(self, 0x58, 0u);
    action::detail::writeField<u32>(self, 0x5c, 0u);
    return self;
}

void TargetFindSpreadToTag::destroy(TargetFindSpreadToTag* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, &self->mSecondHandle);
    botw::abi::call<void>(0x0378da14u, &self->mFirstHandle);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029e29f0, &TargetFindSpreadToTag::construct);
BOTW_EXPORT(0x029e2bb0, &TargetFindSpreadToTag::destroy);

} // namespace uking::behavior
