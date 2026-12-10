// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshSwim.h"

namespace uking::action {

bool NavMeshSwim::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c08u, 0x10489c0cu, 0x1008071cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1008070cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100806fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100806ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100806dcu>>(type);
}

void NavMeshSwim::calc_() { botw::abi::tail_call<void>(0x02306c54u, this); }

void NavMeshSwim::loadParams_() {
    botw::abi::call<void>(0x02306df8u, this);
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02308d70, &NavMeshSwim::loadParams_);
BOTW_EXPORT(0x02308d28, &NavMeshSwim::calc_);
BOTW_EXPORT(0x0230910c, &NavMeshSwim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
