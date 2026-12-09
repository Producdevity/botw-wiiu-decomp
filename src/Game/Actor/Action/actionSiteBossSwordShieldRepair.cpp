// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordShieldRepair.h"

namespace uking::action {

bool SiteBossSwordShieldRepair::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a800u, 0x1048a804u, 0x100a5af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100a5ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100a5ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a5ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a5ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5a90u>>(type);
}

void SiteBossSwordShieldRepair::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }
void SiteBossSwordShieldRepair::loadParams_() { botw::abi::tail_call<void>(0x02344994u, this); }

BOTW_EXPORT(0x023e2998, &SiteBossSwordShieldRepair::leave_);
BOTW_EXPORT(0x023e299c, &SiteBossSwordShieldRepair::loadParams_);
BOTW_EXPORT(0x023e2cac, &SiteBossSwordShieldRepair::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
