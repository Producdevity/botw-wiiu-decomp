// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStick.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Stick::leave_() {
    void* handle =
        (mStickMode == 3) ? static_cast<void*>(mAltHandle) : static_cast<void*>(mDefaultHandle);
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor), handle);
}

bool Stick::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a984u, 0x1048a980u, 0x100a99d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a99b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a99a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9990u>>(type);
}

BOTW_EXPORT(0x023fce7c, &Stick::leave_);
BOTW_EXPORT(0x023fd6c8, &Stick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
