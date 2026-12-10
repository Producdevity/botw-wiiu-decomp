// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoCountActionReservedTimer.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkNoCountActionReservedTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c78u, 0x10488c7cu, 0x100567c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881a0u, 0x104881a4u, 0x100567b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488198u, 0x1048819cu, 0x100567a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10056790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056770u>>(type);
}

bool ForkNoCountActionReservedTimer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02225984u, this, heap);
}
void ForkNoCountActionReservedTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02225988u, this, params);
}
void ForkNoCountActionReservedTimer::leave_() { botw::abi::tail_call<void>(0x02225aacu, this); }

void ForkNoCountActionReservedTimer::loadParams_() {
    botw::abi::call<void>(0x02225540u, this);
    getAITreeVariable(&mIsNextActionReserved_a, "IsNextActionReserved");
}

void ForkNoCountActionReservedTimer::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsNextActionReserved_a), 0x0);
    if (val_1 != 0) {
        return;
    }
    botw::abi::tail_call<void>(0x02225a20u, this);
}

BOTW_EXPORT(0x02215558, &ForkNoCountActionReservedTimer::calc_);
BOTW_EXPORT(0x02215570, &ForkNoCountActionReservedTimer::loadParams_);
BOTW_EXPORT(0x02215550, &ForkNoCountActionReservedTimer::init_);
BOTW_EXPORT(0x02215554, &ForkNoCountActionReservedTimer::enter_);
BOTW_EXPORT(0x0221556c, &ForkNoCountActionReservedTimer::leave_);
BOTW_EXPORT(0x022154fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022254ecu>);
BOTW_EXPORT(0x02215788, &ForkNoCountActionReservedTimer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x02215490,
    &constructActionWithPad<ForkNoCountActionReservedTimer, 0x10056800u, 0x0222547cu, 0x14u>);

} // namespace uking::action
