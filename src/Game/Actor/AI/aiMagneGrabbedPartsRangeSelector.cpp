#include "Game/Actor/AI/aiMagneGrabbedPartsRangeSelector.h"

namespace uking::ai {

void MagneGrabbedPartsRangeSelector::leave_() { botw::abi::call<void>(0x02787fa0u, this); }

bool MagneGrabbedPartsRangeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbb0u, 0x1048cbb4u, 0x10125148u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cba8u, 0x1048cbacu, 0x10125138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10125128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10125118u>>(type);
}

bool MagneGrabbedPartsRangeSelector::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool MagneGrabbedPartsRangeSelector::isFailed() const {
    return forwardOrFlagBool<0x02u, 0x24u>(this);
}

BOTW_EXPORT(0x02758220, &MagneGrabbedPartsRangeSelector::leave_);
BOTW_EXPORT(0x02758724, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02758760, &aiPostLeave);
BOTW_EXPORT(0x02758844, &MagneGrabbedPartsRangeSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0275876c, &MagneGrabbedPartsRangeSelector::isFinished);
BOTW_EXPORT(0x027587d0, &MagneGrabbedPartsRangeSelector::isFailed);

} // namespace uking::ai
