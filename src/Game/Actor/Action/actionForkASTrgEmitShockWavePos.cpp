// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgEmitShockWavePos.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgEmitShockWavePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888f4u, 0x104888f8u, 0x1004dba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888e4u, 0x104888e8u, 0x1004db90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004db80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004db70u>>(type);
}

bool ForkASTrgEmitShockWavePos::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02201940u, this, heap);
}
void ForkASTrgEmitShockWavePos::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02201ae4u, this, params);
}
void ForkASTrgEmitShockWavePos::calc_() { botw::abi::tail_call<void>(0x02201dbcu, this); }
void ForkASTrgEmitShockWavePos::leave_() { botw::abi::tail_call<void>(0x02201e58u, this); }

void ForkASTrgEmitShockWavePos::loadParams_() {
    botw::abi::call<void>(0x02201e5cu, this);
    getStaticParam(&mOffsetPos_s, "OffsetPos");
}

BOTW_EXPORT(0x021edb5c, &ForkASTrgEmitShockWavePos::loadParams_);
BOTW_EXPORT(0x021edb4c, &ForkASTrgEmitShockWavePos::init_);
BOTW_EXPORT(0x021edb50, &ForkASTrgEmitShockWavePos::enter_);
BOTW_EXPORT(0x021edb54, &ForkASTrgEmitShockWavePos::calc_);
BOTW_EXPORT(0x021edb58, &ForkASTrgEmitShockWavePos::leave_);
BOTW_EXPORT(0x021edaf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022012c0u>);
BOTW_EXPORT(0x021edd54, &ForkASTrgEmitShockWavePos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021eda8c,
            &constructActionWithPad<ForkASTrgEmitShockWavePos, 0x1004dbc4u, 0x02201184u, 0x54u>);

} // namespace uking::action
