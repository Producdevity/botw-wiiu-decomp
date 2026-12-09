// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDRCAppNoUseTag.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void DRCAppNoUseTag::loadParams_() {
    botw::abi::call<void>(0x021073a8u, this); // base::loadParams_
    getMapUnitParam(&mDRCAppNoUseCause_m, "DRCAppNoUseCause");
}

bool DRCAppNoUseTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488018u, 0x1048801cu, 0x10034ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487894u, 0x10487898u, 0x10034cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034cb0u>>(type);
}

bool DRCAppNoUseTag::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0210732cu, this, heap);
}
void DRCAppNoUseTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02107334u, this, params);
}
void DRCAppNoUseTag::calc_() { botw::abi::tail_call<void>(0x02107338u, this); }
void DRCAppNoUseTag::leave_() { botw::abi::tail_call<void>(0x021073a4u, this); }

BOTW_EXPORT(0x0216fafc, &DRCAppNoUseTag::init_);
BOTW_EXPORT(0x0216fb00, &DRCAppNoUseTag::enter_);
BOTW_EXPORT(0x0216fb04, &DRCAppNoUseTag::calc_);
BOTW_EXPORT(0x0216fb08, &DRCAppNoUseTag::leave_);
BOTW_EXPORT(0x0216fb0c, &DRCAppNoUseTag::loadParams_);

BOTW_EXPORT(0x0216faa8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021072d8u>);
BOTW_EXPORT(0x0216fe74, &DRCAppNoUseTag::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0216fa3c, &constructActionWithPad<DRCAppNoUseTag, 0x10034d18u, 0x02107274u, 0x0u>);

} // namespace uking::action
