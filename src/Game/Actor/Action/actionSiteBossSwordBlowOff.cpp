// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordBlowOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossSwordBlowOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7d0u, 0x1048a7d4u, 0x100a4b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a6b4u, 0x1048a6b8u, 0x100a4b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898bcu, 0x104898c0u, 0x100a4b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x100a4b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100a4b30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4b20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4b10u>>(type);
}

BOTW_EXPORT(0x023dbf1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023bda00u>);
BOTW_EXPORT(0x023dc254, &SiteBossSwordBlowOff::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023dbeb8,
            &constructActionWithPad<SiteBossSwordBlowOff, 0x100a4b94u, 0x023bd970u, 0xe0u>);

} // namespace uking::action
