// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantHandClapToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantHandClapToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489120u, 0x10489124u, 0x1006495cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489118u, 0x1048911cu, 0x1006494cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1006493cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006492cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006491cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006490cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100648fcu>>(type);
}

bool GiantHandClapToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02367be0u, this, heap);
}

void GiantHandClapToTarget::loadParams_() {
    botw::abi::call<void>(0x0236801cu, this); // base::loadParams_
    getStaticParam(&mAtkBodyScale_s, "AtkBodyScale");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GiantHandClapToTarget::calc_() {
    botw::abi::call<void>(0x02367f38u, this);
    botw::abi::call<void>(0x02950718u, detail::ptrOf(mActor), detail::ptrOf(mTargetPos_d));
}

BOTW_EXPORT(0x0225d9e0, &GiantHandClapToTarget::calc_);
BOTW_EXPORT(0x0225df7c, &GiantHandClapToTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0225d8bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02367b30u>);
BOTW_EXPORT(0x0225d910, &GiantHandClapToTarget::init_);
BOTW_EXPORT(0x0225dae4, &GiantHandClapToTarget::loadParams_);

BOTW_EXPORT(0x0225d84c,
            &constructActionWithPad<GiantHandClapToTarget, 0x10064998u, 0x023679e8u, 0x5cu>);

} // namespace uking::action
