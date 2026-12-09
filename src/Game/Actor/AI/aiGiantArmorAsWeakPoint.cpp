#include "Game/Actor/AI/aiGiantArmorAsWeakPoint.h"

namespace uking::ai {

bool GiantArmorAsWeakPoint::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02652224u, this, heap);
}

bool GiantArmorAsWeakPoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1e8u, 0x1048c1ecu, 0x10100698u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b7a8u, 0x1048b7acu, 0x10100630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10100610u>>(type);
}

void GiantArmorAsWeakPoint::loadParams_() { botw::abi::call<void>(0x02652838u, this); }

BOTW_EXPORT(0x02651c20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026521d0u>);
BOTW_EXPORT(0x02651c74, &GiantArmorAsWeakPoint::init_);
BOTW_EXPORT(0x02652028, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02652064, &aiPostLeave);
BOTW_EXPORT(0x02652070, &GiantArmorAsWeakPoint::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02651db0, &GiantArmorAsWeakPoint::loadParams_);

} // namespace uking::ai
