// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordTornadoAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SiteBossLswordTornadoAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a740u, 0x1048a73cu, 0x100a2850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2820u>>(type);
}

void SiteBossLswordTornadoAttack::loadParams_() {
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mVacuumAcc_s, "VacuumAcc");
    getStaticParam(&mVacuumMaxSpeed_s, "VacuumMaxSpeed");
    getStaticParam(&mVacuumAngle_s, "VacuumAngle");
    getStaticParam(&mVacuumBaseWeight_s, "VacuumBaseWeight");
}

bool SiteBossLswordTornadoAttack::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x02b7d724u, detail::fieldPtr(this, 0x34), heap, 2u,
                          detail::ptrOf(mActor));
    return true;
}

void SiteBossLswordTornadoAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mEndTime_s), 0x0);
    detail::writeField<f32>(this, 0x30, -1.0f);
    detail::writeField<f32>(this, 0x28, fval_1);
    detail::writeField<f32>(this, 0x2c, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mVacuumAcc_s), 0x0);
    detail::writeField<f32>(this, 0x38, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mVacuumMaxSpeed_s), 0x0);
    u8 val_4 = detail::readField<u8>(this, 0xb);
    detail::writeField<f32>(this, 0x3c, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::ptrOf(mVacuumBaseWeight_s), 0x0);
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x40, fval_5);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_4 & 0xfffffffbu)));
}

BOTW_EXPORT(0x023cd420, &SiteBossLswordTornadoAttack::init_);
BOTW_EXPORT(0x023cd450, &SiteBossLswordTornadoAttack::enter_);
BOTW_EXPORT(0x023ce140, &SiteBossLswordTornadoAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023cdd84, &SiteBossLswordTornadoAttack::loadParams_);

} // namespace uking::action
