#include "Game/Actor/AI/aiKeyLockedShutter.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

KeyLockedShutter* KeyLockedShutter::construct(KeyLockedShutter* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<KeyLockedShutter*>(detail::allocObject(0x4cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10116dd0u);

    detail::writeField<u32>(self, 0x40, 0x10116d00u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x20));
    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x2c, 0xffffffffu);
    detail::writeField<u8>(self, 0x3c, 0u);
    detail::writeField<u8>(self, 0x48, 0u);
    detail::writeField<u32>(self, 0x44, 0x01800005u);
    detail::writeField<u32>(self, 0x40, 0x101ad020u);
    detail::writeField<u32>(self, 0x40, 0x101ad478u);
    return self;
}

bool KeyLockedShutter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c79cu, 0x1048c7a0u, 0x10116cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116cd0u>>(type);
}

BOTW_EXPORT(0x026e4fd0, &KeyLockedShutter::construct);
BOTW_EXPORT(0x026e55e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e561c, &aiPostLeave);
BOTW_EXPORT(0x026e562c, &KeyLockedShutter::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
