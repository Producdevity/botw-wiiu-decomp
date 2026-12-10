// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitDynFrame.h"

namespace uking::action {

bool NPCWaitDynFrame::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ee4u, 0x10489ee8u, 0x10088710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489edcu, 0x10489ee0u, 0x10088700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eccu, 0x10489ed0u, 0x100886f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100886e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100886d0u>>(type);
}

bool NPCWaitDynFrame::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0233c180u, this, heap);
}
void NPCWaitDynFrame::calc_() { botw::abi::tail_call<void>(0x0233c1f0u, this); }
void NPCWaitDynFrame::leave_() { botw::abi::tail_call<void>(0x0233c254u, this); }

void NPCWaitDynFrame::loadParams_() {
    botw::abi::call<void>(0x0233c258u, this);
    getDynamicParam(&mDynWaitFrame_d, "DynWaitFrame");
    getDynamicParam(&mDynASName_d, "DynASName");
}

BOTW_EXPORT(0x0233b858, &NPCWaitDynFrame::loadParams_);
BOTW_EXPORT(0x0233b7e0, &NPCWaitDynFrame::init_);
BOTW_EXPORT(0x0233b850, &NPCWaitDynFrame::calc_);
BOTW_EXPORT(0x0233b854, &NPCWaitDynFrame::leave_);
BOTW_EXPORT(0x0233b78c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0233c12cu>);
BOTW_EXPORT(0x0233bf4c, &NPCWaitDynFrame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
