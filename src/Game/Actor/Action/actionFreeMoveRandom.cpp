// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveRandom.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FreeMoveRandom::loadParams_() {
    botw::abi::call<void>(0x0222aadcu, this); // uking::action::FreeMove::loadParams_
    getStaticParam(&mRandVertical_s, "RandVertical");
    getStaticParam(&mRandHorizontal_s, "RandHorizontal");
    getStaticParam(&mRandSpeedMax_s, "RandSpeedMax");
    getStaticParam(&mRandSpeedMin_s, "RandSpeedMin");
    getStaticParam(&mTargetDistance_s, "TargetDistance");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mMoveAreaRadius_s, "MoveAreaRadius");
}

bool FreeMoveRandom::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ec0u, 0x10488ebcu, 0x1005c584u>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a0u, 0x1048829cu, 0x1005c574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c554u>>(type);
}

bool FreeMoveRandom::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0222a858u, this, heap);
}
void FreeMoveRandom::calc_() { botw::abi::tail_call<void>(0x0222a9b8u, this); }
void FreeMoveRandom::leave_() { botw::abi::tail_call<void>(0x0222aa94u, this); }

void FreeMoveRandom::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0222a860u, this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0222d058, &FreeMoveRandom::enter_);
BOTW_EXPORT(0x0222d054, &FreeMoveRandom::init_);
BOTW_EXPORT(0x0222d090, &FreeMoveRandom::calc_);
BOTW_EXPORT(0x0222d094, &FreeMoveRandom::leave_);
BOTW_EXPORT(0x0222d098, &FreeMoveRandom::loadParams_);

BOTW_EXPORT(0x0222d000, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0222a804u>);
BOTW_EXPORT(0x0222e4dc, &FreeMoveRandom::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
