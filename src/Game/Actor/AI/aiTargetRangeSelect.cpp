// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetRangeSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TargetRangeSelect::loadParams_() {
    botw::abi::call<void>(0x02787fa4u, this); // base::loadParams_
    getStaticParam(&mIsXZOnly_s, "IsXZOnly");
}

bool TargetRangeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d400u, 0x1048df8cu, 0x10169264u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cba8u, 0x1048cbacu, 0x10169254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10169244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10169234u>>(type);
}

BOTW_EXPORT(0x02930770, &TargetRangeSelect::loadParams_);

BOTW_EXPORT(0x0293071c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02787c3cu>);
BOTW_EXPORT(0x02930954, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02930a74, &TargetRangeSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
