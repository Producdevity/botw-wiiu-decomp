// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalChangeDamping.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BasicSignalChangeDamping::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487884u, 0x10487888u, 0x10021d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021d8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021d7cu>>(type);
}

bool BasicSignalChangeDamping::init_(sead::Heap* heap) { return true; }

void BasicSignalChangeDamping::enter_(ksys::act::ai::InlineParamPack* params) {}

void BasicSignalChangeDamping::leave_() {}

void BasicSignalChangeDamping::loadParams_() {
    getStaticParam(&mLinearDamping_s, "LinearDamping");
    getStaticParam(&mAngularDamping_s, "AngularDamping");
}

void BasicSignalChangeDamping::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_2 == 0) {
        return;
    }
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mLinearDamping_s), 0x0);
    botw::abi::call<void>(0x0348ce64u, val_2, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mAngularDamping_s), 0x0);
    botw::abi::call<void>(0x0348cf04u, val_2, fval_4);
}

BOTW_EXPORT(0x021064f0, &BasicSignalChangeDamping::calc_);
BOTW_EXPORT(0x021066b8, &BasicSignalChangeDamping::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02106490, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021064e4, &BasicSignalChangeDamping::init_);
BOTW_EXPORT(0x021064ec, &BasicSignalChangeDamping::enter_);
BOTW_EXPORT(0x02106560, &BasicSignalChangeDamping::leave_);
BOTW_EXPORT(0x02106564, &BasicSignalChangeDamping::loadParams_);

BOTW_EXPORT(0x02106420, &constructAction<BasicSignalChangeDamping, 0x10021dd4u>);

} // namespace uking::action
