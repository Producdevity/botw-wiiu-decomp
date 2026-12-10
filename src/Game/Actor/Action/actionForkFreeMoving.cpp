// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFreeMoving.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkFreeMoving::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ae8u, 0x10488aecu, 0x10052e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x10052e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052df4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052de4u>>(type);
}

bool ForkFreeMoving::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231744u, this, heap);
}
void ForkFreeMoving::calc_() { botw::abi::tail_call<void>(0x02231758u, this); }
void ForkFreeMoving::leave_() { botw::abi::tail_call<void>(0x0223175cu, this); }
void ForkFreeMoving::loadParams_() { botw::abi::tail_call<void>(0x02231768u, this); }

void ForkFreeMoving::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0223174cu, this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02206eb8, &ForkFreeMoving::enter_);
BOTW_EXPORT(0x02206eb4, &ForkFreeMoving::init_);
BOTW_EXPORT(0x02206ef0, &ForkFreeMoving::calc_);
BOTW_EXPORT(0x02206ef4, &ForkFreeMoving::leave_);
BOTW_EXPORT(0x02206ef8, &ForkFreeMoving::loadParams_);
BOTW_EXPORT(0x02206e60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x02206fdc, &ForkFreeMoving::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02206dfc, &constructActionWithPad<ForkFreeMoving, 0x10052e2cu, 0x02231678u, 0x10u>);

} // namespace uking::action
