// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtObject.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LookAtObject::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899acu, 0x104899b0u, 0x1007a254u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x1007a234u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x1007a224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007a1f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a1e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a1d4u>>(type);
}

bool LookAtObject::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02432944u, this, heap);
}
void LookAtObject::loadParams_() { botw::abi::tail_call<void>(0x02432958u, this); }

BOTW_EXPORT(0x022e78a0, &LookAtObject::init_);
BOTW_EXPORT(0x022e78a4, &LookAtObject::loadParams_);
BOTW_EXPORT(0x022e764c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024328f0u>);
BOTW_EXPORT(0x022e7d94, &LookAtObject::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e75e8, &constructActionWithPad<LookAtObject, 0x1007a278u, 0x02432724u, 0x70u>);

} // namespace uking::action
