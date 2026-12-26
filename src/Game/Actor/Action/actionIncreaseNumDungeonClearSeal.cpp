// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreaseNumDungeonClearSeal.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void IncreaseNumDungeonClearSeal::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getDynamicParam(&mValue_d, "Value");
}

bool IncreaseNumDungeonClearSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489670u, 0x10489674u, 0x10071d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071d30u>>(type);
}

void IncreaseNumDungeonClearSeal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mValue_d), 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0307cd30u, &mActorName_s, val_1);
    if (res_2 == 0) {
        botw::abi::call<void>(0x0307cda0u, &mActorName_s);
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x03074cc0u, res_2);
    botw::abi::call<void>(0x0307cd5cu, &mActorName_s, static_cast<s32>(*mValue_d));
}

void IncreaseNumDungeonClearSeal::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x03074d70u, res_2);
    if (res_3 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x022a87d0, &IncreaseNumDungeonClearSeal::enter_);
BOTW_EXPORT(0x022a8848, &IncreaseNumDungeonClearSeal::calc_);
BOTW_EXPORT(0x022a8774, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a88bc, &IncreaseNumDungeonClearSeal::loadParams_);
BOTW_EXPORT(0x022a8ec8, &IncreaseNumDungeonClearSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
