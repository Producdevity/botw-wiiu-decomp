// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnEnterSwapActorBase.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void OnEnterSwapActorBase::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mOnGroundPos_s, "OnGroundPos");
}

bool OnEnterSwapActorBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f5cu, 0x10489f60u, 0x1008a088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1008a000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089fe0u>>(type);
}

bool OnEnterSwapActorBase::init_(sead::Heap* heap) {
    constexpr u32 kActorCreateMgr = 0x1047c2b8u;
    constexpr u32 kHeaps = 0x10463f6cu;
    constexpr u32 kFixedSafeStringVtable = 0x1008a040u;
    if (!botw::abi::call<bool>(0x0221d9ecu, this, heap))
        return false;
    botw::GuestLocal<sead::FixedSafeString<64>> name(kFixedSafeStringVtable);
    if (detail::vcallAt<u32>(this, 0x0c, 0x104, name.ptr()) == 0u || *name->cstr() == '\0')
        return true;
    name->callAssureTermination();
    auto* proc =
        botw::abi::call<void*>(0x037b5cb8u, detail::readGlobalPtr(kActorCreateMgr), name->cstr(),
                               detail::readPtr(detail::readGlobalPtr(kHeaps), 0x10), 0u, 1u, 0u);
    auto* link = &mSwapActor;
    if (proc != nullptr)
        botw::abi::call<void>(0x0378dce8u, link, proc, 0u);
    else
        botw::abi::call<void>(0x0378da14u, link);
    return true;
}

BOTW_EXPORT(0x02342dd0, &OnEnterSwapActorBase::loadParams_);

BOTW_EXPORT(0x023430e8, &OnEnterSwapActorBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02342664, &OnEnterSwapActorBase::init_);

} // namespace uking::action
