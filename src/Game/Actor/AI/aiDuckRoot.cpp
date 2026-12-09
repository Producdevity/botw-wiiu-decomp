#include "Game/Actor/AI/aiDuckRoot.h"

namespace uking::ai {

bool DuckRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x027fb15cu, this, heap); }

void DuckRoot::leave_() { botw::abi::call<void>(0x027fc514u, this); }

bool DuckRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb20u, 0x1048bb24u, 0x100e4b74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x100e4b64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4b54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4b44u>>(type);
}

void DuckRoot::loadParams_() { botw::abi::call<void>(0x027fc594u, this); }

BOTW_EXPORT(0x025823b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fb01cu>);
BOTW_EXPORT(0x0258240c, &DuckRoot::init_);
BOTW_EXPORT(0x0258247c, &DuckRoot::leave_);
BOTW_EXPORT(0x02582884, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025828c0, &aiPostLeave);
BOTW_EXPORT(0x025828d0, &DuckRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02582480, &DuckRoot::loadParams_);

} // namespace uking::ai
