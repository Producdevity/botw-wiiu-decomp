#include "Game/Actor/AI/aiStalHeadPartRoot.h"

namespace uking::ai {

bool StalHeadPartRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025e7548u, this, heap);
}

void StalHeadPartRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool StalHeadPartRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc74u, 0x1048dc78u, 0x1015e848u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1015e838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015e818u>>(type);
}

void StalHeadPartRoot::loadParams_() { botw::abi::call<void>(0x025e83dcu, this); }

BOTW_EXPORT(0x028fba10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025e7324u>);
BOTW_EXPORT(0x028fba64, &StalHeadPartRoot::init_);
BOTW_EXPORT(0x028fbc00, &StalHeadPartRoot::leave_);
BOTW_EXPORT(0x028fbca0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028fbcdc, &aiPostLeave);
BOTW_EXPORT(0x028fbe50, &StalHeadPartRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028fbc04, &StalHeadPartRoot::loadParams_);

} // namespace uking::ai
