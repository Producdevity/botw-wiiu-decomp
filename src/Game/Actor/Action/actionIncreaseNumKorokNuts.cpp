// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreaseNumKorokNuts.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void IncreaseNumKorokNuts::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getDynamicParam(&mValue_d, "Value");
}

bool IncreaseNumKorokNuts::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489678u, 0x1048967cu, 0x10071ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071e98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071e88u>>(type);
}

void IncreaseNumKorokNuts::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mValue_d), 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0307cd30u, &mActorName_s, val_1);
    if (res_2 != 0) {
        botw::abi::call<void>(0x030747f8u, res_2);
        botw::abi::call<void>(0x0307cd5cu, &mActorName_s, static_cast<s32>(*mValue_d));
        return;
    }
    botw::abi::call<void>(0x0307cda0u, &mActorName_s);
    detail::setFailed(this);
}

void IncreaseNumKorokNuts::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x030748a8u, res_2);
    if (res_3 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x022a907c, &IncreaseNumKorokNuts::enter_);
BOTW_EXPORT(0x022a90f4, &IncreaseNumKorokNuts::calc_);
BOTW_EXPORT(0x022a9020, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a9168, &IncreaseNumKorokNuts::loadParams_);
BOTW_EXPORT(0x022a9774, &IncreaseNumKorokNuts::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
