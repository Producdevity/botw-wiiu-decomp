// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshFly.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NavMeshFly::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bb8u, 0x10489bbcu, 0x1007f3e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007f3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007f3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f3b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f3a0u>>(type);
}

void NavMeshFly::calc_() { botw::abi::tail_call<void>(0x02306c54u, this); }

void NavMeshFly::loadParams_() {
    botw::abi::call<void>(0x02306df8u, this);
    getStaticParam(&mASName_s, "ASName");
}

void NavMeshFly::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x7c), res_1);
    botw::abi::call<void>(0x02306cb8u, this);
}

BOTW_EXPORT(0x023052bc, &NavMeshFly::leave_);
BOTW_EXPORT(0x02305300, &NavMeshFly::loadParams_);
BOTW_EXPORT(0x023052b8, &NavMeshFly::calc_);
BOTW_EXPORT(0x02305490, &NavMeshFly::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
