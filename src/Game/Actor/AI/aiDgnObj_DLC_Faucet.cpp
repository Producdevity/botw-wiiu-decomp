#include "Game/Actor/AI/aiDgnObj_DLC_Faucet.h"

namespace uking::ai {

bool DgnObj_DLC_Faucet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9ecu, 0x1048b9e8u, 0x100e0468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0448u>>(type);
}

BOTW_EXPORT(0x025620a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02562bcc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02562c08, &aiPostLeave);
BOTW_EXPORT(0x02562c14, &DgnObj_DLC_Faucet::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
