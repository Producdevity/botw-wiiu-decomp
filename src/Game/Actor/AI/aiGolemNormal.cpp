#include "Game/Actor/AI/aiGolemNormal.h"

namespace uking::ai {

bool GolemNormal::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x025c2384u, this, heap); }

bool GolemNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c268u, 0x1048c26cu, 0x10102590u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x10102570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102550u>>(type);
}

void GolemNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x0265b55c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x0265b5b0, &GolemNormal::init_);
BOTW_EXPORT(0x0265bdbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265bdf8, &aiPostLeave);
BOTW_EXPORT(0x0265be14, &GolemNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0265b834, &GolemNormal::loadParams_);

} // namespace uking::ai
