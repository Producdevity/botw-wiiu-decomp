// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObjDLCSpurGearB01.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DgnObjDLCSpurGearB01::calc_() {
    botw::abi::call<void>(0x0224e0b4u, this);
    if (botw::abi::call<u32>(0x037ffec8u, detail::readGlobalPtr(0x1047c3d8u)) != 0) {
        const f32 z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mSavedPos.z)));
        const f32 y = static_cast<f32>(static_cast<f64>(static_cast<f32>(mSavedPos.y)));
        const f32 x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mSavedPos.x)));
        mStartPos.z = z;
        mStartPos.y = y;
        mStartPos.x = x;
    }
    const f32 sz = static_cast<f32>(static_cast<f64>(static_cast<f32>(mStartPos.z)));
    const f32 sy = static_cast<f32>(static_cast<f64>(static_cast<f32>(mStartPos.y)));
    const f32 sx = static_cast<f32>(static_cast<f64>(static_cast<f32>(mStartPos.x)));
    mSavedPos.z = sz;
    mSavedPos.y = sy;
    mSavedPos.x = sx;
}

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
void DgnObjDLCSpurGearB01::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0224dde0u, this, params);
    const f64 z = static_cast<f32>(mStartPos.z);
    const f64 y = static_cast<f32>(mStartPos.y);
    mSavedPos.z = static_cast<f32>(z);
    const f64 x = static_cast<f32>(mStartPos.x);
    mSavedPos.y = static_cast<f32>(y);
    mSavedPos.x = static_cast<f32>(x);
}
void DgnObjDLCSpurGearB01::leave_() { botw::abi::tail_call<void>(0x0224e464u, this); }
void DgnObjDLCSpurGearB01::loadParams_() { botw::abi::tail_call<void>(0x0224e508u, this); }

BOTW_EXPORT(0x02075e84, &DgnObjDLCSpurGearB01::init_);
BOTW_EXPORT(0x02075e88, &DgnObjDLCSpurGearB01::enter_);
BOTW_EXPORT(0x02075ecc, &DgnObjDLCSpurGearB01::calc_);
BOTW_EXPORT(0x02075f3c, &DgnObjDLCSpurGearB01::leave_);
BOTW_EXPORT(0x02075f40, &DgnObjDLCSpurGearB01::loadParams_);
BOTW_EXPORT(0x02075e30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0224dd18u>);
BOTW_EXPORT(0x0207601c, &DgnObjDLCSpurGearB01::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
