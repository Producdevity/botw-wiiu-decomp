// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalElectricWaterBall.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ChemicalElectricWaterBall::calc_() {
    const u32 chem_val = botw::abi::call<u32>(0x0213f960u, this);
    botw::abi::call<void>(0x0213f8a0u, this, chem_val);

    void* actor = detail::ptrOf(mActor);
    if (static_cast<s32>(*detail::ptrOf(mDeleteTime_s)) >= 0) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x68));
        if (detail::readField<f32>(this, 0x68) <= detail::readGlobal<f32>(0x1002b63cu)) {
            botw::abi::call<void>(0x0378a374u, actor, 0u);
        }
    }

    if (detail::readField<u8>(this, 0x74) != 0u) {
        const void* bind_actor =
            botw::abi::call<const void*>(0x03125ad0u, detail::fieldPtr(this, 0x78), actor);
        if (bind_actor == nullptr || detail::readField<u8>(bind_actor, 0x54) != 1u) {
            botw::abi::call<void>(0x0378a374u, actor, 0u);
        }
    }

    if (detail::readField<u8>(this, 0xe4) == 0u) {
        botw::abi::call<void>(0x0213fb04u, this);
    }

    if (detail::readBool(*detail::ptrOf(mScaleKeep_s))) {
        if (void* rigid_body = botw::abi::call<void*>(0x03799d7cu, actor, 0u)) {
            detail::writeField<f32>(rigid_body, 0x158, detail::readGlobal<f32>(0x1002b638u));
        }
    }
}

void ChemicalElectricWaterBall::loadParams_() {
    botw::abi::call<void>(0x0213efc0u, this); // uking::action::ChemicalAttack::loadParams_
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mScaleKeep_s, "ScaleKeep");
    getAITreeVariable(&mChemicalBulletBindActor_a, "ChemicalBulletBindActor");
}

bool ChemicalElectricWaterBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c58u, 0x10487c5cu, 0x1002b5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1002b578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1002b568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002b558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002b548u>>(type);
}

bool ChemicalElectricWaterBall::init_(sead::Heap* heap) {
    constexpr u32 kChemicalAttackInit = 0x0213ee88u;
    if (botw::abi::call<u32>(kChemicalAttackInit, this, heap) == 0u)
        return false;
    detail::writePtr(detail::ptrOf(mChemicalBulletBindActor_a), 0, mBulletLink);
    return true;
}

BOTW_EXPORT(0x0213fb5c, &ChemicalElectricWaterBall::calc_);
BOTW_EXPORT(0x0213fc84, &ChemicalElectricWaterBall::loadParams_);

BOTW_EXPORT(0x02140084, &ChemicalElectricWaterBall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0213f520, &ChemicalElectricWaterBall::init_);

} // namespace uking::action
