// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyLookRisingToTgtHeight.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LevelFlyLookRisingToTgtHeight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489964u, 0x10489968u, 0x10078fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048995cu, 0x10489960u, 0x10078fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048994cu, 0x10489950u, 0x10078facu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078f9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078f8cu>>(type);
}

bool LevelFlyLookRisingToTgtHeight::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e4520u, this, heap);
}
void LevelFlyLookRisingToTgtHeight::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022e4524u, this, params);
}
void LevelFlyLookRisingToTgtHeight::calc_() { botw::abi::tail_call<void>(0x022e4528u, this); }
void LevelFlyLookRisingToTgtHeight::leave_() { botw::abi::tail_call<void>(0x022e452cu, this); }
void LevelFlyLookRisingToTgtHeight::loadParams_() { botw::abi::tail_call<void>(0x022e4530u, this); }

BOTW_EXPORT(0x022e1038, &LevelFlyLookRisingToTgtHeight::init_);
BOTW_EXPORT(0x022e103c, &LevelFlyLookRisingToTgtHeight::enter_);
BOTW_EXPORT(0x022e1040, &LevelFlyLookRisingToTgtHeight::calc_);
BOTW_EXPORT(0x022e1044, &LevelFlyLookRisingToTgtHeight::leave_);
BOTW_EXPORT(0x022e1048, &LevelFlyLookRisingToTgtHeight::loadParams_);
BOTW_EXPORT(0x022e0fe4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e44ccu>);
BOTW_EXPORT(0x022e1144, &LevelFlyLookRisingToTgtHeight::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x022e0f80,
    &constructActionWithPad<LevelFlyLookRisingToTgtHeight, 0x10078fdcu, 0x022e4468u, 0x68u>);

} // namespace uking::action
