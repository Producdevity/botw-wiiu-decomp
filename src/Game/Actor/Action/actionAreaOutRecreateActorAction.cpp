// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaOutRecreateActorAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AreaOutRecreateActorAction::destroy(AreaOutRecreateActorAction* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1029f078u);
#endif
    detail::writeField<u32>(self, 0x18, 0x1029f198u);

    if (void* buf = detail::readPtr<void>(self, 0x20); buf != nullptr) {
        void* heap_mgr = detail::readGlobalPtr(0x1046c8b0u);
        void* heap = botw::abi::call<void*>(0x030a9eb8u, heap_mgr, buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, buf);
        detail::writeField<u32>(self, 0x1c, 0u);
        detail::writeField<u32>(self, 0x20, 0u);
    }

    detail::writeField<u32>(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(ksys::act::ai::ActionBase::kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool AreaOutRecreateActorAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbccu, 0x1049297cu, 0x1029f060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029f050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029f040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029f030u>>(type);
}

bool AreaOutRecreateActorAction::init_(sead::Heap* heap) {
    constexpr u32 kActorNameParam = 0x20;
    constexpr u32 kActorPosParam = 0x21;
    return initAreaActionParams<2>(mAreaParams, heap, {kActorNameParam, kActorPosParam});
}

BOTW_EXPORT(0x0328043c, &AreaOutRecreateActorAction::destroy);
BOTW_EXPORT(0x032809d8, &AreaOutRecreateActorAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032807fc, &AreaOutRecreateActorAction::init_);

} // namespace uking::action
