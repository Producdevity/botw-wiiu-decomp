#include "Game/Actor/AI/aiDungeonRotateTag4WindApp.h"

namespace uking::ai {

bool DungeonRotateTag4WindApp::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02589b3cu, this, heap);
}

void DungeonRotateTag4WindApp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02589b44u, this, params);
    mRotState = 0;
    mCurrentAngle = 0.0f;
    mRotStep = 0;
    const f32 rad = static_cast<f32>(*mRotDeg_s) * 0.01745329238474369f;
    botw::abi::call<void>(0x0307b700u, rad, 0.0f, -rad);
    vcallSelf<void, 0x164u>(this);
}

void DungeonRotateTag4WindApp::leave_() { botw::abi::call<void>(0x02589cfcu, this); }

bool DungeonRotateTag4WindApp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb90u, 0x1048bb94u, 0x100e614cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb78u, 0x1048bb7cu, 0x100e613cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e612cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e611cu>>(type);
}

void DungeonRotateTag4WindApp::loadParams_() { botw::abi::call<void>(0x02589d00u, this); }

BOTW_EXPORT(0x025892bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02589ae8u>);
BOTW_EXPORT(0x02589310, &DungeonRotateTag4WindApp::init_);
BOTW_EXPORT(0x02589314, &DungeonRotateTag4WindApp::enter_);
BOTW_EXPORT(0x0258938c, &DungeonRotateTag4WindApp::leave_);
BOTW_EXPORT(0x02589908, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02589944, &aiPostLeave);
BOTW_EXPORT(0x02589968, &DungeonRotateTag4WindApp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02589390, &DungeonRotateTag4WindApp::loadParams_);

} // namespace uking::ai
