// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObjDLCSpurGearB01.h"

namespace uking::action {

bool DgnObjDLCSpurGearB01::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ea4u, 0x10486ea8u, 0x1000cb04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e9cu, 0x10486ea0u, 0x1000caf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000cae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000cad4u>>(type);
}

bool DgnObjDLCSpurGearB01::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0224dd90u, this, heap);
}
void DgnObjDLCSpurGearB01::leave_() { botw::abi::tail_call<void>(0x0224e464u, this); }
void DgnObjDLCSpurGearB01::loadParams_() { botw::abi::tail_call<void>(0x0224e508u, this); }

BOTW_EXPORT(0x02075e84, &DgnObjDLCSpurGearB01::init_);
BOTW_EXPORT(0x02075f3c, &DgnObjDLCSpurGearB01::leave_);
BOTW_EXPORT(0x02075f40, &DgnObjDLCSpurGearB01::loadParams_);
BOTW_EXPORT(0x02075e30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0224dd18u>);
BOTW_EXPORT(0x0207601c, &DgnObjDLCSpurGearB01::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
