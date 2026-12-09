// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwitchDistance.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SwitchDistance::loadParams_() {
    botw::abi::call<void>(0x02912b28u, this); // base::loadParams_
    getStaticParam(&mOnDis_s, "OnDis");
    getStaticParam(&mOffsetDis_s, "OffsetDis");
    getStaticParam(&mChangeSeq_s, "ChangeSeq");
}

bool SwitchDistance::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291296cu, this, heap);
}

void SwitchDistance::leave_() { botw::abi::call<void>(0x02912b24u, this); }

bool SwitchDistance::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd7cu, 0x1048dd80u, 0x10162cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x10162ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162cc0u>>(type);
}

BOTW_EXPORT(0x02912e18, &SwitchDistance::loadParams_);

BOTW_EXPORT(0x02912db4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02912918u>);
BOTW_EXPORT(0x02912e08, &SwitchDistance::init_);
BOTW_EXPORT(0x02912e14, &SwitchDistance::leave_);
BOTW_EXPORT(0x02913598, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029135e4, &SwitchDistance::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
