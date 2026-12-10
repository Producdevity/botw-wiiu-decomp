// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEndByPartsActorEnd.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkEndByPartsActorEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488aa4u, 0x10488aa8u, 0x100522bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x100522acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005229cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005228cu>>(type);
}

bool ForkEndByPartsActorEnd::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}
void ForkEndByPartsActorEnd::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkEndByPartsActorEnd::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this);
    getStaticParam(&mPartsKey_s, "PartsKey");
}

void ForkEndByPartsActorEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0221d9f4u, this);
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x32c);
    if (res_1 != 0) {
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x02203660, &ForkEndByPartsActorEnd::enter_);
BOTW_EXPORT(0x02203734, &ForkEndByPartsActorEnd::loadParams_);
BOTW_EXPORT(0x0220365c, &ForkEndByPartsActorEnd::init_);
BOTW_EXPORT(0x02203730, &ForkEndByPartsActorEnd::leave_);
BOTW_EXPORT(0x02203608, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02203868, &ForkEndByPartsActorEnd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
