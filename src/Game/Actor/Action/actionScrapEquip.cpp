// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionScrapEquip.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ScrapEquip::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a404u, 0x1048a408u, 0x10098690u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10098680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10098670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10098660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098640u>>(type);
}

bool ScrapEquip::init_(sead::Heap* heap) { return true; }

void ScrapEquip::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void ScrapEquip::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDropSpd_s, "DropSpd");
}

void ScrapEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02345624u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100986a4u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02398e94, &ScrapEquip::enter_);
BOTW_EXPORT(0x023991a0, &ScrapEquip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02398e38, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02398e8c, &ScrapEquip::init_);
BOTW_EXPORT(0x02398fe8, &ScrapEquip::leave_);
BOTW_EXPORT(0x02398fec, &ScrapEquip::loadParams_);

BOTW_EXPORT(0x02398dc8, &constructActionWithPad<ScrapEquip, 0x100986c8u, 0x023455c0u, 0x8u>);

} // namespace uking::action
