// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShootArrowRain.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SiteBossShootArrowRain::loadParams_() {
    botw::abi::call<void>(0x023d4dc4u,
                          this); // uking::action::SiteBossShootNormalArrow::loadParams_
    getStaticParam(&mArrowType_s, "ArrowType");
}

bool SiteBossShootArrowRain::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a77cu, 0x1048a780u, 0x100a3480u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a774u, 0x1048a778u, 0x100a3460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a3450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a3440u>>(type);
}

bool SiteBossShootArrowRain::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023d464cu, this, heap);
}
void SiteBossShootArrowRain::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023d499cu, this, params);
}
void SiteBossShootArrowRain::calc_() { botw::abi::tail_call<void>(0x023d4a1cu, this); }
void SiteBossShootArrowRain::leave_() { botw::abi::tail_call<void>(0x023d4d8cu, this); }

BOTW_EXPORT(0x023d26c4, &SiteBossShootArrowRain::init_);
BOTW_EXPORT(0x023d26c8, &SiteBossShootArrowRain::enter_);
BOTW_EXPORT(0x023d26cc, &SiteBossShootArrowRain::calc_);
BOTW_EXPORT(0x023d26d0, &SiteBossShootArrowRain::leave_);
BOTW_EXPORT(0x023d26d4, &SiteBossShootArrowRain::loadParams_);

BOTW_EXPORT(0x023d2670, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023d45f8u>);
BOTW_EXPORT(0x023d2dbc, &SiteBossShootArrowRain::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023d2604,
            &constructActionWithPad<SiteBossShootArrowRain, 0x100a34f0u, 0x023d44ccu, 0x7cu>);

} // namespace uking::action
