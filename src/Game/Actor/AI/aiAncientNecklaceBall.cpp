#include "Game/Actor/AI/aiAncientNecklaceBall.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

AncientNecklaceBall* AncientNecklaceBall::construct(AncientNecklaceBall* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AncientNecklaceBall*>(detail::allocObject(0x11cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027e8d64u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100c92b4u);

    detail::writeField<u32>(self, 0x9c, 0u);
    detail::writeField<u32>(self, 0xa0, 0u);
    detail::writeGuestPtr(self, 0xa4, 0x10263a00u);
    detail::writeGuestPtr(self, 0xa8, 0x10263910u);

    const u32 f_val = detail::readGlobal<u32>(0x100c91bcu);
    detail::writeField<u32>(self, 0xac, f_val);
    detail::writeField<u32>(self, 0xb0, f_val);
    detail::writeField<u32>(self, 0xb4, f_val);
    detail::writeField<u32>(self, 0xb8, f_val);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0xbc));

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* slot = detail::addOffset(self, 0xc8);
    detail::writeField<u32>(slot, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x4, 0x080000abu);
    detail::writeField<u8>(slot, 0x8, 0u);
    detail::writeGuestPtr(slot, 0x0c, 0x100c9184u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(slot, 0x10));
    detail::writeField<u32>(slot, 0x1c, 0u);
    detail::writeField<u32>(slot, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(slot, 0x10), detail::globalPtr(actor_addr),
                          0u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(slot, 0x1c, 0u);

    void* proc_hold = detail::addOffset(self, 0xe8);
    botw::abi::call<void>(0x0378dca0u, proc_hold);
    detail::writeField<u32>(proc_hold, 0x0c, 0xffffffffu);
    detail::writeField<u32>(proc_hold, 0x10, 0xffffffffu);
    detail::writeField<u32>(proc_hold, 0x14, 0u);
    detail::writeField<u32>(proc_hold, 0x18, 0u);
    detail::writeField<u8>(proc_hold, 0x1c, 0u);
    detail::writeGuestPtr(proc_hold, 0x20, 0x100c919cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(proc_hold, 0x24));
    detail::writeField<u32>(proc_hold, 0x30, 0u);
    return self;
}

BOTW_EXPORT(0x024cc518, &AncientNecklaceBall::construct);
BOTW_EXPORT(0x024cdc54, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024cdc90, &aiPostLeave);

} // namespace uking::ai
