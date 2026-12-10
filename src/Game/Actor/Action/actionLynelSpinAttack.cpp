// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelSpinAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LynelSpinAttack::loadParams_() {
    botw::abi::call<void>(0x02228684u, this); // base::loadParams_
    getStaticParam(&mMinLoopTime_s, "MinLoopTime");
    getStaticParam(&mLoopEndAngle_s, "LoopEndAngle");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mLoopASName_s, "LoopASName");
    getStaticParam(&mEndASName_s, "EndASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelSpinAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a1cu, 0x10489a18u, 0x1007b4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e84u, 0x10488e88u, 0x1007b4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e7cu, 0x10488e80u, 0x1007b4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1007b4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b480u>>(type);
}

bool LynelSpinAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022289e8u, this, heap);
}
void LynelSpinAttack::leave_() { botw::abi::tail_call<void>(0x02228b14u, this); }

void LynelSpinAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022289f0u, this);
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
    botw::abi::call<void>(0x022eeb90u, this, &mStartASName_s);
    detail::writeField<u32>(this, 0x70, static_cast<u32>(0u));
    detail::writeField<u32>(this, 0x6c, static_cast<u32>(0u));
}

BOTW_EXPORT(0x022eec28, &LynelSpinAttack::enter_);
BOTW_EXPORT(0x022eeb8c, &LynelSpinAttack::init_);
BOTW_EXPORT(0x022ef18c, &LynelSpinAttack::leave_);
BOTW_EXPORT(0x022ef190, &LynelSpinAttack::loadParams_);

BOTW_EXPORT(0x022eeb38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02228630u>);
BOTW_EXPORT(0x022ef670, &LynelSpinAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
