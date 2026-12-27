// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossWalkAttack.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool PriestBossWalkAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5ccu, 0x1048d5c8u, 0x10143938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143918u>>(type);
}

bool PriestBossWalkAttack::init_(sead::Heap* heap) { return true; }

void PriestBossWalkAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* obj = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (!obj) {
        setFailed();
        return;
    }

    void* lock = detail::addOffset(obj, 0x198);
    botw::abi::call<void>(0x030bb668u, lock);

    auto& flags1d4 = fieldAt<be<u32>>(obj, 0x1d4u);
    flags1d4 = static_cast<u32>(flags1d4) | 0x00010000u;
    flags1d4 = static_cast<u32>(flags1d4) & 0xffdfefffu;

    fieldAt<u8>(obj, 0x248u) = 0u;

    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const u32 qnan0 = detail::readGlobal<u32>(0x10486b1cu);
    detail::writeField<u32>(obj, 0x15c, qnan0);
    detail::writeField<u32>(obj, 0x160, qnan0);
    detail::writeField<u32>(obj, 0x164, qnan0);

    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const u32 qnan1 = detail::readGlobal<u32>(0x10486b1cu);
    const u32 zero_bits = detail::readGlobal<u32>(0x10143948u);
    detail::writeField<u32>(obj, 0x168, qnan1);
    detail::writeField<u32>(obj, 0x1f0, zero_bits);
    detail::writeField<u32>(obj, 0x170, qnan1);
    detail::writeField<u32>(obj, 0x280, zero_bits);
    fieldAt<u8>(obj, 0x197u) = 0u;
    detail::writeField<u32>(obj, 0x1f8, zero_bits);
    detail::writeField<u32>(obj, 0x16c, qnan1);
    detail::writeField<u32>(obj, 0x1f4, zero_bits);

    botw::abi::call<void>(0x030bb69cu, lock);
    botw::abi::call<void>(0x034676b4u, obj, rawPtr(mTargetPos_d));
    botw::abi::call<void>(0x03467784u, obj, static_cast<f32>(*rawPtr(mGoalDistanceTolerance_s)));

    if (botw::abi::call<u32>(0x02841c58u, this) == 0u) {
        botw::abi::call<void>(0x02841edcu, this);
    } else {
        botw::abi::call<void>(0x02841e34u, this);
    }
    mFlag50 = false;
}

void PriestBossWalkAttack::loadParams_() {
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mAngleNeedTurn_s, "AngleNeedTurn");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x02843114, &PriestBossWalkAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02841bfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02841c50, &PriestBossWalkAttack::init_);
BOTW_EXPORT(0x02841f84, &PriestBossWalkAttack::enter_);
BOTW_EXPORT(0x028428ec, &PriestBossWalkAttack::loadParams_);

} // namespace uking::ai
