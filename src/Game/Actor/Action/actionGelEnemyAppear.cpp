// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelEnemyAppear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GelEnemyAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ffcu, 0x10489000u, 0x10061674u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875a8u, 0x104875acu, 0x10061664u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10061654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10061644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10061634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061614u>>(type);
}

void GelEnemyAppear::calc_() { botw::abi::tail_call<void>(0x0234565cu, this); }
void GelEnemyAppear::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

BOTW_EXPORT(0x0224ee2c, &GelEnemyAppear::calc_);
BOTW_EXPORT(0x0224eec8, &GelEnemyAppear::loadParams_);
BOTW_EXPORT(0x0224ed24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224f1d8, &GelEnemyAppear::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0224ecc0, &constructActionWithPad<GelEnemyAppear, 0x100616e8u, 0x020d40b8u, 0x8u>);

} // namespace uking::action
