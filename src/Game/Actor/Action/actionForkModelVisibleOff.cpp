// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkModelVisibleOff.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkModelVisibleOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c20u, 0x10488c24u, 0x10055d28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10055d18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055d08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055cf8u>>(type);
}

bool ForkModelVisibleOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkModelVisibleOff::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mUseFadeIn_s, "UseFadeIn");
    getStaticParam(&mUseASEvent_s, "UseASEvent");
}

void ForkModelVisibleOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0221d9f4u, this);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mUseASEvent_s), 0x0);
    if (val_1 != 0) {
        return;
    }
    botw::abi::call<void>(0x02212ea4u, this, 0u);
}

void ForkModelVisibleOff::calc_() {
    botw::abi::call<void>(0x0221da14u, this);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mUseASEvent_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 0x14u, 0u, 0u, 0u);
    if (res_2 == 0) {
        u32 res_3 = botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 0x14u, 0u, 0u, 0u);
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x02212ea4u, this, 0u);
        return;
    } else {
        botw::abi::call<void>(0x02212ea4u, this, 1u);
        u32 res_4 = botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 0x14u, 0u, 0u, 0u);
        if (res_4 == 0) {
            return;
        }
        botw::abi::call<void>(0x02212ea4u, this, 0u);
        return;
    }
}

void ForkModelVisibleOff::leave_() {
    botw::abi::call<void>(0x0221da18u, this);
    botw::abi::call<void>(0x02212ea4u, this, 1u);
}

BOTW_EXPORT(0x02212efc, &ForkModelVisibleOff::enter_);
BOTW_EXPORT(0x02212f44, &ForkModelVisibleOff::calc_);
BOTW_EXPORT(0x02212fd8, &ForkModelVisibleOff::leave_);
BOTW_EXPORT(0x02213180, &ForkModelVisibleOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02212e4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02212ea0, &ForkModelVisibleOff::init_);
BOTW_EXPORT(0x02213010, &ForkModelVisibleOff::loadParams_);

BOTW_EXPORT(0x02212ddc,
            &constructActionWithPad<ForkModelVisibleOff, 0x10055d5cu, 0x0221d928u, 0x8u>);

} // namespace uking::action
