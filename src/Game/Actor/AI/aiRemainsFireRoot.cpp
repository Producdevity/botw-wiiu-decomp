#include "Game/Actor/AI/aiRemainsFireRoot.h"

namespace uking::ai {

bool RemainsFireRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02862e28u, this, heap);
}

void RemainsFireRoot::leave_() { botw::abi::call<void>(0x02863280u, this); }

bool RemainsFireRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d758u, 0x1048d75cu, 0x10148958u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x10148948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148928u>>(type);
}

BOTW_EXPORT(0x02861838, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02862dd4u>);
BOTW_EXPORT(0x0286188c, &RemainsFireRoot::init_);
BOTW_EXPORT(0x02862128, &RemainsFireRoot::leave_);
BOTW_EXPORT(0x028626d4, &aiPostLeave);
BOTW_EXPORT(0x028626e0, &RemainsFireRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
