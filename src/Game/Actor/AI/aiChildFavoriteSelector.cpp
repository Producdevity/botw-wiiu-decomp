#include "Game/Actor/AI/aiChildFavoriteSelector.h"

namespace uking::ai {

bool ChildFavoriteSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02540ed0u, this, heap);
}

void ChildFavoriteSelector::leave_() { botw::abi::call<void>(0x0254111cu, this); }

bool ChildFavoriteSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ChildFavoriteSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7dcu, 0x1048b7e0u, 0x100da140u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b7d4u, 0x1048b7d8u, 0x100da130u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da110u>>(type);
}

void ChildFavoriteSelector::loadParams_() { botw::abi::call<void>(0x02541120u, this); }

BOTW_EXPORT(0x0254058c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02540e7cu>);
BOTW_EXPORT(0x025405e0, &ChildFavoriteSelector::init_);
BOTW_EXPORT(0x025405ec, &ChildFavoriteSelector::leave_);
BOTW_EXPORT(0x02540684, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025406c0, &aiPostLeave);
BOTW_EXPORT(0x025406cc, &ChildFavoriteSelector::isFinished);
BOTW_EXPORT(0x025407a8, &ChildFavoriteSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02540528, (&constructAiZero<ChildFavoriteSelector, 0x02540e0cu, 0x100da158u, 0x0u>));
BOTW_EXPORT(0x025405f0, &ChildFavoriteSelector::loadParams_);

} // namespace uking::ai
