// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantEnemyWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantEnemyWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489110u, 0x10489114u, 0x100647bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489108u, 0x1048910cu, 0x100647acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1006479cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006478cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006477cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006476cu>>(type);
}

bool GiantEnemyWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0225d274u, this, heap);
}
void GiantEnemyWalk::calc_() { botw::abi::tail_call<void>(0x0225d280u, this); }
void GiantEnemyWalk::leave_() { botw::abi::tail_call<void>(0x0225d284u, this); }
void GiantEnemyWalk::loadParams_() { botw::abi::tail_call<void>(0x0225d288u, this); }

void GiantEnemyWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0225d27cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100647d0u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0225d5c4, &GiantEnemyWalk::enter_);
BOTW_EXPORT(0x0225d5c0, &GiantEnemyWalk::init_);
BOTW_EXPORT(0x0225d614, &GiantEnemyWalk::calc_);
BOTW_EXPORT(0x0225d618, &GiantEnemyWalk::leave_);
BOTW_EXPORT(0x0225d61c, &GiantEnemyWalk::loadParams_);
BOTW_EXPORT(0x0225d56c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0225d218u>);
BOTW_EXPORT(0x0225d6cc, &GiantEnemyWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0225d508, &constructActionWithPad<GiantEnemyWalk, 0x100647dcu, 0x0225d1acu, 0x84u>);

} // namespace uking::action
