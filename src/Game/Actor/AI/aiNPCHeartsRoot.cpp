#include "Game/Actor/AI/aiNPCHeartsRoot.h"

namespace uking::ai {

bool NPCHeartsRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027b83f0u, this, heap);
}

void NPCHeartsRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NPCHeartsRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce50u, 0x1048ce54u, 0x1012ede4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012edd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012edc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012edb4u>>(type);
}

void NPCHeartsRoot::loadParams_() { botw::abi::call<void>(0x027bdaacu, this); }

BOTW_EXPORT(0x027a0a70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027b8364u>);
BOTW_EXPORT(0x027a0ac4, &NPCHeartsRoot::init_);
BOTW_EXPORT(0x027a0b14, &NPCHeartsRoot::leave_);
BOTW_EXPORT(0x027a0b94, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a0bd0, &aiPostLeave);
BOTW_EXPORT(0x027a0be4, &NPCHeartsRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a0b18, &NPCHeartsRoot::loadParams_);

} // namespace uking::ai
