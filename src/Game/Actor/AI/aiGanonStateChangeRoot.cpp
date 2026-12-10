#include "Game/Actor/AI/aiGanonStateChangeRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GanonStateChangeRoot::leave_() { botw::abi::call<void>(0x02950904u, rawPtr(mActor)); }

bool GanonStateChangeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c184u, 0x1048c180u, 0x100fee30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fee20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fee10u>>(type);
}

BOTW_EXPORT(0x026462cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026469d4, &GanonStateChangeRoot::leave_);
BOTW_EXPORT(0x0264726c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026472a8, &aiPostLeave);
BOTW_EXPORT(0x026472b4, &GanonStateChangeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
