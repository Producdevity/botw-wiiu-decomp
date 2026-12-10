// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossThunderSign.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LastBossThunderSign::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489944u, 0x10489948u, 0x10078d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078ce4u>>(type);
}

bool LastBossThunderSign::init_(sead::Heap* heap) { return true; }

void LastBossThunderSign::leave_() {}

void LastBossThunderSign::loadParams_() { getStaticParam(&mSignTime_s, "SignTime"); }

void LastBossThunderSign::enter_(ksys::act::ai::InlineParamPack* params) {
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mSignTime_s), 0x0);
    detail::writeField<f32>(this, 0x1c, -1.0f);
    detail::writeField<f32>(this, 0x14, fval_1);
    detail::writeField<f32>(this, 0x18, fval_1);
    u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c, params);
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x031982f0u, res_2, 1u);
}

void LastBossThunderSign::calc_() {
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x14));
    f32 fval_1 = detail::readField<f32>(this, 0x14);
    if (fval_1 > 1.1920929e-07f) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x022e09dc, &LastBossThunderSign::enter_);
BOTW_EXPORT(0x022e0a3c, &LastBossThunderSign::calc_);
BOTW_EXPORT(0x022e0bac, &LastBossThunderSign::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022e0980, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022e09d4, &LastBossThunderSign::init_);
BOTW_EXPORT(0x022e0a88, &LastBossThunderSign::leave_);
BOTW_EXPORT(0x022e0a8c, &LastBossThunderSign::loadParams_);

} // namespace uking::action
