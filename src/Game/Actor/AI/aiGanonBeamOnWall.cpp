#include "Game/Actor/AI/aiGanonBeamOnWall.h"

namespace uking::ai {

bool GanonBeamOnWall::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027231fcu, this, heap);
}

void GanonBeamOnWall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027233b4u, this, params);
    mFlags.set(Flag_Changeable);
}

void GanonBeamOnWall::leave_() { botw::abi::call<void>(0x02724a1cu, this); }

bool GanonBeamOnWall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0dcu, 0x1048c0e0u, 0x100fc408u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x100fc3f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fc3e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fc3d8u>>(type);
}

void GanonBeamOnWall::loadParams_() { botw::abi::call<void>(0x02724aa4u, this); }

BOTW_EXPORT(0x02636524, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02722ee0u>);
BOTW_EXPORT(0x02636578, &GanonBeamOnWall::init_);
BOTW_EXPORT(0x0263657c, &GanonBeamOnWall::enter_);
BOTW_EXPORT(0x026365b8, &GanonBeamOnWall::leave_);
BOTW_EXPORT(0x02636640, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0263667c, &aiPostLeave);
BOTW_EXPORT(0x02636688, &GanonBeamOnWall::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026365bc, &GanonBeamOnWall::loadParams_);

} // namespace uking::ai
