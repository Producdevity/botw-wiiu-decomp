// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeltConveyor.h"

namespace uking::action {

bool BeltConveyor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879e0u, 0x104879dcu, 0x100255a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025580u>>(type);
}

bool BeltConveyor::init_(sead::Heap* heap) { return true; }

void BeltConveyor::loadParams_() {
    getStaticParam(&mASRate_s, "ASRate");
    getStaticParam(&mIsReverse_s, "IsReverse");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mRotateSpeed_m, "RotateSpeed");
}

void BeltConveyor::calc_() { botw::abi::tail_call<void>(0x021161c8u, this); }

void BeltConveyor::leave_() { botw::abi::tail_call<void>(0x02116390u, this, 0u); }

BOTW_EXPORT(0x02116a00, &BeltConveyor::leave_);
BOTW_EXPORT(0x021169fc, &BeltConveyor::calc_);
BOTW_EXPORT(0x021172a8, &BeltConveyor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02116154, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021161c0, &BeltConveyor::init_);
BOTW_EXPORT(0x02116a08, &BeltConveyor::loadParams_);

} // namespace uking::action
