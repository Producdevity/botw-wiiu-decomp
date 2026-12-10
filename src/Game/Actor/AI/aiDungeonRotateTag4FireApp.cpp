#include "Game/Actor/AI/aiDungeonRotateTag4FireApp.h"

namespace uking::ai {

bool DungeonRotateTag4FireApp::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02589b3cu, this, heap);
}

void DungeonRotateTag4FireApp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02589b44u, this, params);
    mRotStep = 0;
    mCurrentAngle = 0.0f;
    mRotState = 0;
    const f32 rad = static_cast<f32>(*mRotDeg_s) * 0.01745329238474369f;
    botw::abi::call<void>(0x0307b77cu, rad, 0.0f);
    vcallSelf<void, 0x164u>(this);
}

void DungeonRotateTag4FireApp::leave_() { botw::abi::call<void>(0x02589cfcu, this); }

bool DungeonRotateTag4FireApp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb80u, 0x1048bb84u, 0x100e5dbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb78u, 0x1048bb7cu, 0x100e5dacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5d8cu>>(type);
}

void DungeonRotateTag4FireApp::loadParams_() { botw::abi::call<void>(0x02589d00u, this); }

BOTW_EXPORT(0x02588160, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02589ae8u>);
BOTW_EXPORT(0x025881b4, &DungeonRotateTag4FireApp::init_);
BOTW_EXPORT(0x025881b8, &DungeonRotateTag4FireApp::enter_);
BOTW_EXPORT(0x0258822c, &DungeonRotateTag4FireApp::leave_);
BOTW_EXPORT(0x025886d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02588714, &aiPostLeave);
BOTW_EXPORT(0x02588738, &DungeonRotateTag4FireApp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02588230, &DungeonRotateTag4FireApp::loadParams_);

} // namespace uking::ai
