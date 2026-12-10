// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgAerialTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkASTrgAerialTurn::loadParams_() {
    getStaticParam(&mPosStayRatio_s, "PosStayRatio");
    getStaticParam(&mRotStayRatio_s, "RotStayRatio");
    getStaticParam(&mAngSpd_s, "AngSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsOnASEventChangeable_s, "IsOnASEventChangeable");
    getStaticParam(&mIsUpdateRotSpd_s, "IsUpdateRotSpd");
}

bool ForkASTrgAerialTurn::init_(sead::Heap* heap) { return true; }

void ForkASTrgAerialTurn::leave_() {}

bool ForkASTrgAerialTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888a0u, 0x1048889cu, 0x1004d0ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004d0dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004d0ccu>>(type);
}

void ForkASTrgAerialTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkASTrgAerialTurn::calc_() {
    botw::abi::call<void>(0x021eb588u, this);
    botw::abi::call<void>(0x021eb800u, this);
}

BOTW_EXPORT(0x021eb578, &ForkASTrgAerialTurn::enter_);
BOTW_EXPORT(0x021eb93c, &ForkASTrgAerialTurn::calc_);
BOTW_EXPORT(0x021eb974, &ForkASTrgAerialTurn::loadParams_);

BOTW_EXPORT(0x021eb51c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021eb570, &ForkASTrgAerialTurn::init_);
BOTW_EXPORT(0x021eb970, &ForkASTrgAerialTurn::leave_);
BOTW_EXPORT(0x021ec118, &ForkASTrgAerialTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
