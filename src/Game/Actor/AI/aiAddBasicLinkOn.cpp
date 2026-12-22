#include "Game/Actor/AI/aiAddBasicLinkOn.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

AddBasicLinkOn* AddBasicLinkOn::construct(AddBasicLinkOn* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AddBasicLinkOn*>(detail::allocObject(0x48u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    const u32 actor_raw = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x0c, 0x100c6960u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);

    detail::writeField<u8>(self, 0x30, 0u);
    detail::writeField<u32>(self, 0x28, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x34, 0x100c68c8u);
    detail::writeField<u32>(self, 0x2c, 0x08000044u);
    detail::writeField<u32>(self, 0x34, 0x100c68e0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x38));
    detail::writeField<u32>(self, 0x44, 0u);
    return self;
}

bool AddBasicLinkOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b14cu, 0x1048b150u, 0x100c68a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6888u>>(type);
}

bool AddBasicLinkOn::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddBasicLinkOn::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x024bd41c, &AddBasicLinkOn::construct);
BOTW_EXPORT(0x024bda00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bda3c, &aiPostLeave);
BOTW_EXPORT(0x024bda50, &AddBasicLinkOn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024bdb0c, &AddBasicLinkOn::isFinished);
BOTW_EXPORT(0x024bdb48, &AddBasicLinkOn::isFailed);

} // namespace uking::ai
