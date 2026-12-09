#include "Game/Actor/AI/aiTargetHomeRangeSelect.h"

namespace uking::ai {

bool TargetHomeRangeSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02787c90u, this, heap);
}

void TargetHomeRangeSelect::leave_() { botw::abi::call<void>(0x02787fa0u, this); }

bool TargetHomeRangeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dea8u, 0x1048dea4u, 0x101664ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cba8u, 0x1048cbacu, 0x101664bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101664acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016649cu>>(type);
}

bool TargetHomeRangeSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetHomeRangeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void TargetHomeRangeSelect::loadParams_() { botw::abi::call<void>(0x02787fa4u, this); }

BOTW_EXPORT(0x02921c04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02787c3cu>);
BOTW_EXPORT(0x02921c58, &TargetHomeRangeSelect::init_);
BOTW_EXPORT(0x02921c64, &TargetHomeRangeSelect::leave_);
BOTW_EXPORT(0x02921d84, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02921dc0, &aiPostLeave);
BOTW_EXPORT(0x02921ea4, &TargetHomeRangeSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02921dcc, &TargetHomeRangeSelect::isFinished);
BOTW_EXPORT(0x02921e30, &TargetHomeRangeSelect::isFailed);

BOTW_EXPORT(0x02921c68, &TargetHomeRangeSelect::loadParams_);

} // namespace uking::ai
