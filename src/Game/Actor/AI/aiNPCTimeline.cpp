#include "Game/Actor/AI/aiNPCTimeline.h"

namespace uking::ai {

bool NPCTimeline::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x03276d5cu, this, heap); }

void NPCTimeline::leave_() { botw::abi::call<void>(0x03277200u, this); }

bool NPCTimeline::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cee8u, 0x1048ceecu, 0x10132a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b304u, 0x1048b308u, 0x10132a24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132a14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132a04u>>(type);
}

void NPCTimeline::loadParams_() { botw::abi::call<void>(0x03277204u, this); }

BOTW_EXPORT(0x027cc1ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027cc240, &NPCTimeline::init_);
BOTW_EXPORT(0x027cc33c, &NPCTimeline::leave_);
BOTW_EXPORT(0x027cc668, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027cc6a4, &aiPostLeave);
BOTW_EXPORT(0x027cc6b8, &NPCTimeline::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027cc188, (&constructAiZero<NPCTimeline, 0x03276cf0u, 0x10132a60u, 0x0u>));
BOTW_EXPORT(0x027cc340, &NPCTimeline::loadParams_);

} // namespace uking::ai
