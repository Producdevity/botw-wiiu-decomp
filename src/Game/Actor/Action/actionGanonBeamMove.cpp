// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeamMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GanonBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f60u, 0x10488f5cu, 0x1005ee1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x1005ee0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005edfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005edecu>>(type);
}

bool GanonBeamMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02110a84u, this, heap);
}
void GanonBeamMove::calc_() { botw::abi::tail_call<void>(0x02110eb8u, this); }
void GanonBeamMove::leave_() { botw::abi::tail_call<void>(0x021115a4u, this); }

void GanonBeamMove::loadParams_() {
    botw::abi::call<void>(0x021115a8u, this);
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void GanonBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02110b50u, this, params);
    u32 res_1 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
    auto* gval_2 = detail::readGlobalPtr(0x10485cd8u);
    if (gval_2 != nullptr) {
        if (res_1 == 0) {
            f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
            detail::writeField<f32>(this, 0x50, fval_3);
            f32 fval_4 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            detail::writeField<f32>(this, 0x54, fval_4);
            f32 fval_5 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
            detail::writeField<f32>(this, 0x58, fval_5);
            return;
        }
        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_6 == 0) {
            f32 fval_7 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
            detail::writeField<f32>(this, 0x50, fval_7);
            f32 fval_8 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            detail::writeField<f32>(this, 0x54, fval_8);
            f32 fval_9 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
            detail::writeField<f32>(this, 0x58, fval_9);
            return;
        }
        if (res_1 == 0) {
            f32 fval_10 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
            detail::writeField<f32>(this, 0x50, fval_10);
            f32 fval_11 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            detail::writeField<f32>(this, 0x54, fval_11);
            f32 fval_12 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
            detail::writeField<f32>(this, 0x58, fval_12);
            return;
        }
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_1), 0x204);
        detail::writeField<f32>(this, 0x50, fval_13);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(res_1), 0x214);
        detail::writeField<f32>(this, 0x54, fval_14);
        f32 fval_15 = detail::readField<f32>(detail::globalPtr(res_1), 0x224);
        detail::writeField<f32>(this, 0x58, fval_15);
        botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
        return;
    } else {
        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1005ee2cu));
        if (res_1 == 0) {
            f32 fval_16 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
            detail::writeField<f32>(this, 0x50, fval_16);
            f32 fval_17 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            detail::writeField<f32>(this, 0x54, fval_17);
            f32 fval_18 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
            detail::writeField<f32>(this, 0x58, fval_18);
            return;
        }
        u32 res_19 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                          detail::globalPtr(0x10485cdcu));
        if (res_19 == 0) {
            f32 fval_20 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
            detail::writeField<f32>(this, 0x50, fval_20);
            f32 fval_21 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            detail::writeField<f32>(this, 0x54, fval_21);
            f32 fval_22 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
            detail::writeField<f32>(this, 0x58, fval_22);
            return;
        }
        if (res_1 == 0) {
            f32 fval_23 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
            detail::writeField<f32>(this, 0x50, fval_23);
            f32 fval_24 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
            detail::writeField<f32>(this, 0x54, fval_24);
            f32 fval_25 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
            detail::writeField<f32>(this, 0x58, fval_25);
            return;
        }
        f32 fval_26 = detail::readField<f32>(detail::globalPtr(res_1), 0x204);
        detail::writeField<f32>(this, 0x50, fval_26);
        f32 fval_27 = detail::readField<f32>(detail::globalPtr(res_1), 0x214);
        detail::writeField<f32>(this, 0x54, fval_27);
        f32 fval_28 = detail::readField<f32>(detail::globalPtr(res_1), 0x224);
        detail::writeField<f32>(this, 0x58, fval_28);
        botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
        return;
    }
}

BOTW_EXPORT(0x0223ca60, &GanonBeamMove::enter_);
BOTW_EXPORT(0x0223cb58, &GanonBeamMove::loadParams_);
BOTW_EXPORT(0x0223ca5c, &GanonBeamMove::init_);
BOTW_EXPORT(0x0223cb50, &GanonBeamMove::calc_);
BOTW_EXPORT(0x0223cb54, &GanonBeamMove::leave_);
BOTW_EXPORT(0x0223ca08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0223ce9c, &GanonBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
