// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredPreJumpAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TimeredPreJumpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aca4u, 0x1048aca8u, 0x100b2ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a114u, 0x1048a118u, 0x100b2ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a100u, 0x1048a0fcu, 0x100b2aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2a80u>>(type);
}

bool TimeredPreJumpAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02362a4cu, this, heap);
}
void TimeredPreJumpAttack::leave_() { botw::abi::tail_call<void>(0x02362a58u, this); }

void TimeredPreJumpAttack::loadParams_() {
    botw::abi::call<void>(0x02362a5cu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void TimeredPreJumpAttack::calc_() {
    botw::abi::call<void>(0x02362a54u, this);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x68), -1.0f);
    f32 fval_1 = detail::readField<f32>(this, 0x68);
    if (!(fval_1 < 0.0f)) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0242b3f8, &TimeredPreJumpAttack::calc_);
BOTW_EXPORT(0x0242b454, &TimeredPreJumpAttack::loadParams_);
BOTW_EXPORT(0x0242b368, &TimeredPreJumpAttack::init_);
BOTW_EXPORT(0x0242b450, &TimeredPreJumpAttack::leave_);
BOTW_EXPORT(0x0242b570, &TimeredPreJumpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242b6b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023629f8u>);

} // namespace uking::action
