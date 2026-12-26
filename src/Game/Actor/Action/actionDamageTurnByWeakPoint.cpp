// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDamageTurnByWeakPoint.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DamageTurnByWeakPoint::loadParams_() {
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool DamageTurnByWeakPoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d8cu, 0x10487d88u, 0x1002e8a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e880u>>(type);
}

void DamageTurnByWeakPoint::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x104867bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, detail::globalPtr(0x104867b8u));
            u32 val_2 = detail::readField<u32>(this, 0x1c);
            botw::abi::call<void>(0x037946f0u, this, val_2, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_3 == 0) {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
            u32 val_4 = detail::readField<u32>(this, 0x1c);
            botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
            u32 val_5 = detail::readField<u32>(this, 0x1c);
            botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
            return;
        }
        f32 fval_6 = detail::readField<f32>(detail::ptrOf(mActor), 0x9b0);
        detail::writeField<f32>(this, 0x24, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::ptrOf(mActor), 0x9c0);
        detail::writeField<f32>(this, 0x28, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::ptrOf(mActor), 0x9d0);
        detail::writeField<f32>(this, 0x2c, fval_8);
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
        u32 val_9 = detail::readField<u32>(this, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, val_9, 0u, 0u, 0u, -1.0f);
        botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867b8u, static_cast<u32>(0x1002e8e0u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, detail::globalPtr(0x104867b8u));
            u32 val_10 = detail::readField<u32>(this, 0x1c);
            botw::abi::call<void>(0x037946f0u, this, val_10, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
            return;
        }
        u32 res_11 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_11 == 0) {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
            u32 val_12 = detail::readField<u32>(this, 0x1c);
            botw::abi::call<void>(0x037946f0u, this, val_12, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
            u32 val_13 = detail::readField<u32>(this, 0x1c);
            botw::abi::call<void>(0x037946f0u, this, val_13, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
            return;
        }
        f32 fval_14 = detail::readField<f32>(detail::ptrOf(mActor), 0x9b0);
        detail::writeField<f32>(this, 0x24, fval_14);
        f32 fval_15 = detail::readField<f32>(detail::ptrOf(mActor), 0x9c0);
        detail::writeField<f32>(this, 0x28, fval_15);
        f32 fval_16 = detail::readField<f32>(detail::ptrOf(mActor), 0x9d0);
        detail::writeField<f32>(this, 0x2c, fval_16);
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
        u32 val_17 = detail::readField<u32>(this, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, val_17, 0u, 0u, 0u, -1.0f);
        botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
        return;
    }
}

void DamageTurnByWeakPoint::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 0x29u, 0u, 0u, 0u);
    if (res_1 == 0) {
        botw::abi::call<void>(0x0214fe6cu, this);
        botw::abi::call<void>(0x0214fe7cu, this);
        u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_2 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x0214fd5cu, this);
        botw::abi::call<void>(0x0214fe7cu, this);
        u32 res_3 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_3 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x0214fc78, &DamageTurnByWeakPoint::enter_);
BOTW_EXPORT(0x0214ff20, &DamageTurnByWeakPoint::calc_);
BOTW_EXPORT(0x0214fc1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214ffc4, &DamageTurnByWeakPoint::loadParams_);
BOTW_EXPORT(0x02150340, &DamageTurnByWeakPoint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
