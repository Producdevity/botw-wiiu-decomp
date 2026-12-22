#include "Game/Actor/AI/aiAddDemoCall.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

AddDemoCall* AddDemoCall::construct(AddDemoCall* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AddDemoCall*>(action::detail::allocObject(0x5cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    action::detail::setVtable(self, 0xc, 0x100c70ecu);
    action::detail::writeField<u32>(self, 0x20, 0u);
    action::detail::writeField<u32>(self, 0x24, 0u);
    for (s32 off = 0x28; off <= 0x30; off += 8) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }

    const u32 actor_raw = action::detail::readField<u32>(self, 0x0);
    action::detail::writeGuestPtr(self, 0x38, actor_raw + 0x3d4u);
    action::detail::writeField<u32>(self, 0x3c, 0x08000044u);
    action::detail::writeField<u8>(self, 0x40, 0u);
    action::detail::setVtable(self, 0x44, 0x100c6e4cu);
    action::detail::setVtable(self, 0x44, 0x100c6e64u);
    botw::abi::call<void>(0x0378dca0u, action::detail::addOffset(self, 0x48));
    action::detail::writeField<u32>(self, 0x54, 0u);
    action::detail::writeField<u8>(self, 0x58, 0u);
    return self;
}

bool AddDemoCall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b164u, 0x1048b168u, 0x100c6e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6e0cu>>(type);
}

bool AddDemoCall::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddDemoCall::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x024bf05c, &AddDemoCall::construct);
BOTW_EXPORT(0x024bff50, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bff8c, &aiPostLeave);
BOTW_EXPORT(0x024bffe0, &AddDemoCall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c009c, &AddDemoCall::isFinished);
BOTW_EXPORT(0x024c00d8, &AddDemoCall::isFailed);

} // namespace uking::ai
