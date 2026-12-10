// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossSlowWarpMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PriestBossSlowWarpMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048716cu, 0x10487170u, 0x10011940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10011930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10011920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011900u>>(type);
}

void PriestBossSlowWarpMove::calc_() { botw::abi::tail_call<void>(0x022f90a4u, this); }
void PriestBossSlowWarpMove::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

void PriestBossSlowWarpMove::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getStaticParam(&mASName_s, "ASName");
}

void PriestBossSlowWarpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x90);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0209097c, &PriestBossSlowWarpMove::enter_);
BOTW_EXPORT(0x020909e4, &PriestBossSlowWarpMove::loadParams_);
BOTW_EXPORT(0x020909dc, &PriestBossSlowWarpMove::calc_);
BOTW_EXPORT(0x020909e0, &PriestBossSlowWarpMove::leave_);
BOTW_EXPORT(0x02090b24, &PriestBossSlowWarpMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
