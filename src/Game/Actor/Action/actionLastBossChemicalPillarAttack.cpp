// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossChemicalPillarAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LastBossChemicalPillarAttack::loadParams_() {
    getStaticParam(&mPillarNum_s, "PillarNum");
    getStaticParam(&mAttackEndWait_s, "AttackEndWait");
    getStaticParam(&mCreateInterval_s, "CreateInterval");
    getStaticParam(&mPillarYOffset_s, "PillarYOffset");
}

bool LastBossChemicalPillarAttack::init_(sead::Heap* heap) { return true; }

void LastBossChemicalPillarAttack::leave_() {}

bool LastBossChemicalPillarAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898c8u, 0x104898c4u, 0x100770f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007706cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007705cu>>(type);
}

bool LastBossChemicalPillarAttack::isChangeable() const {
    u32 res_1 = botw::abi::call<u32>(0x02b62bc8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0x44);
    if (static_cast<s32>(res_2) == 9) {
        return true;
    }
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0x44);
    if (static_cast<s32>(res_3) == 10) {
        return true;
    }
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0x44);
    if (static_cast<s32>(res_4) != 0x16) {
        return false;
    }
    return true;
}

BOTW_EXPORT(0x022ce83c, &LastBossChemicalPillarAttack::isChangeable);
BOTW_EXPORT(0x022cf394, &LastBossChemicalPillarAttack::loadParams_);

BOTW_EXPORT(0x022ce7e8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ce8e0, &LastBossChemicalPillarAttack::init_);
BOTW_EXPORT(0x022cf390, &LastBossChemicalPillarAttack::leave_);
BOTW_EXPORT(0x022cfcd0, &LastBossChemicalPillarAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
