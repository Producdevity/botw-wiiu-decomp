// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHopFlyByTriggers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HopFlyByTriggers::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489414u, 0x10489410u, 0x1006b6d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b6c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b6b4u>>(type);
}

bool HopFlyByTriggers::init_(sead::Heap* heap) { return true; }

void HopFlyByTriggers::loadParams_() {
    getStaticParam(&mXZSpeedMax_s, "XZSpeedMax");
    getStaticParam(&mHopAccRatio_s, "HopAccRatio");
    getStaticParam(&mASName_s, "ASName");
}

void HopFlyByTriggers::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        botw::abi::call<void>(0x02b6157cu, detail::fieldPtr(this, 0x20), res_1);
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
        u32 val_2 = detail::readField<u32>(this, 0x18);
        botw::abi::call<void>(0x037946f0u, this, val_2, 0u, 0u, 0u, -1.0f);
        botw::abi::call<void>(0x0227d96cu, this);
        return;
    }
    detail::setFailed(this);
}

void HopFlyByTriggers::calc_() {
    botw::abi::call<void>(0x0227d96cu, this);
    botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.449999988f);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

void HopFlyByTriggers::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x20), res_1);
}

BOTW_EXPORT(0x0227da34, &HopFlyByTriggers::enter_);
BOTW_EXPORT(0x0227dad0, &HopFlyByTriggers::calc_);
BOTW_EXPORT(0x0227db2c, &HopFlyByTriggers::leave_);
BOTW_EXPORT(0x0227dcf0, &HopFlyByTriggers::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227d534, &HopFlyByTriggers::init_);
BOTW_EXPORT(0x0227db68, &HopFlyByTriggers::loadParams_);

} // namespace uking::action
