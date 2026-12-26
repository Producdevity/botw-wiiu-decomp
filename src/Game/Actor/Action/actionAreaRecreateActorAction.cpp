// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaRecreateActorAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AreaRecreateActorAction::destroy(AreaRecreateActorAction* self, u32 delete_flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1029f268u);
    detail::writeField<u32>(self, 0x18, 0x1029f378u);
    if (void* buf = detail::readPtr(self, 0x20); buf != nullptr) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, buf);
        detail::writeField<u32>(self, 0x1c, 0u);
        detail::writeField<u32>(self, 0x20, 0u);
    }
    detail::writeField<u32>(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((delete_flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool AreaRecreateActorAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbd0u, 0x10492980u, 0x1029f250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029f240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029f230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029f220u>>(type);
}

bool AreaRecreateActorAction::init_(sead::Heap* heap) {
    constexpr u32 kActorNameParam = 0x20;
    constexpr u32 kActorPosParam = 0x21;
    return initAreaActionParams<2>(mAreaParams, heap, {kActorNameParam, kActorPosParam});
}

BOTW_EXPORT(0x03280ad4, &AreaRecreateActorAction::destroy);
BOTW_EXPORT(0x03280e60, &AreaRecreateActorAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03280c7c, &AreaRecreateActorAction::init_);

} // namespace uking::action
