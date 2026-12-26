// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossBeamMove.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void PriestBossBeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mContactWaitFrame_s, "ContactWaitFrame");
    getStaticParam(&mReflectDeccel_s, "ReflectDeccel");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void PriestBossBeamMove::leave_() {}

bool PriestBossBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870f4u, 0x104870f0u, 0x10010d2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010d0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010cfcu>>(type);
}

bool PriestBossBeamMove::isFinished() {
    constexpr u32 kIsInContact = 0x02c19940u;
    constexpr u32 kGetContact = 0x02c19904u;
    constexpr u32 kIsReflected = 0x0208a82cu;
    constexpr u32 kIsGuarded = 0x0208abc4u;
    constexpr u32 kGetTransform = 0x03488a30u;
    constexpr u32 kSetTransform = 0x03486cd4u;
    constexpr u32 kSetVelocity = 0x03489708u;
    constexpr u32 kZeroVector = 0x10549dd0u;
    auto* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(kIsInContact, actor) != 0u) {
        const auto* contact = botw::abi::call<const void*>(kGetContact, actor, 0);
        if (contact != nullptr && (botw::abi::call<u32>(kIsReflected, this, contact) != 0u ||
                                   botw::abi::call<u32>(kIsGuarded, this, contact) != 0u)) {
            return mFlags.isOn(Flag_Finished);
        }
    }
    if (mIsHit != 0u)
        return mFlags.isOn(Flag_Finished);
    if (mIsAttackOver == 0u || !mFlags.isOn(Flag_Finished))
        return false;
    if (mIsStopped == 0u) {
        botw::GuestLocal<actor::Mtx34> mtx;
        botw::abi::call<void>(kGetTransform, detail::ptrOf(mBeamBody), mtx.ptr());
        botw::abi::call<void>(kSetTransform, detail::ptrOf(mAttackBody), mtx.ptr(), 1);
        botw::abi::call<void>(kSetVelocity, detail::ptrOf(mAttackBody),
                              detail::globalPtr(kZeroVector), std::numeric_limits<f32>::epsilon());
        mIsStopped = 1;
    }
    return true;
}

BOTW_EXPORT(0x0208b620, &PriestBossBeamMove::loadParams_);

BOTW_EXPORT(0x0208a09c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208b4f8, &PriestBossBeamMove::leave_);
BOTW_EXPORT(0x0208ba3c, &PriestBossBeamMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0208b4fc, &PriestBossBeamMove::isFinished);

} // namespace uking::action
