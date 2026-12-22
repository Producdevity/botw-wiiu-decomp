// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionUnarmedLargeAttack.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void UnarmedLargeAttack::destroy(UnarmedLargeAttack* self, u32 flags) {
    if (!self)
        return;
    if (void* sub = detail::addOffset(self, 0x38)) {
        void* cb = detail::readPtr(self, 0x40);
        detail::writeField<u32>(self, 0x48, 0x100b5e20u);
        if (cb != nullptr)
            detail::vcallAt<void>(cb, 0x1c, 0x64, sub);
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x04), 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool UnarmedLargeAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ada4u, 0x1048ada8u, 0x100b5e58u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ada0u, 0x1048ad9cu, 0x100b5e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b5e10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b5e00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b5df0u>>(type);
}

BOTW_EXPORT(0x02440bf8, &UnarmedLargeAttack::destroy);
BOTW_EXPORT(0x02440d6c, &UnarmedLargeAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02440b94,
            &constructActionWithPad<UnarmedLargeAttack, 0x100b5e70u, 0x0243f440u, 0x88u>);

} // namespace uking::action
