// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyShieldSearchOrBattle.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ShieldWeaponTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x100f21c4u>;

} // namespace

bool EnemyShieldSearchOrBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be3cu, 0x1048be40u, 0x100f2194u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f2184u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f2174u>>(type);
}

bool EnemyShieldSearchOrBattle::init_(sead::Heap* heap) { return true; }

void EnemyShieldSearchOrBattle::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x100f2224u>("SearchShield"))) {
            if (aiIsChildFinished(child)) {
                setFinished();
            } else {
                setFailed();
            }
            return;
        }
        if (!aiIsChildFinished(child) && botw::abi::call<u32>(0x025f22ecu, this) != 0u &&
            botw::abi::call<u32>(0x025f24acu, this, 1u) != 0u) {
            botw::abi::call<void>(0x025f2398u, this);
            return;
        }
        botw::abi::call<void>(0x025f2054u, this);
        return;
    }

    if (!aiIsChildChangeable(child))
        return;

    if (!aiIsCurrentChildRaw(this, rodataStr<0x100f2224u>("SearchShield"))) {
        if (static_cast<u8>(mShouldSearchShield) != 0u &&
            botw::abi::call<u32>(0x025f22ecu, this) != 0u &&
            botw::abi::call<u32>(0x025f24acu, this, 1u) != 0u) {
            botw::abi::call<void>(0x025f2398u, this);
        }
        return;
    }

    if (botw::abi::call<u32>(0x0378da88u, mShieldLink) != 0u)
        return;

    if (botw::abi::call<u32>(0x025f24acu, this, 0u) == 0u) {
        botw::abi::call<void>(0x025f2054u, this);
        return;
    }

    void* proc = botw::abi::call<void*>(0x0378de50u, mShieldLink, 0u, 0u);
    void* weapon = dynamicCast<ShieldWeaponTypeNode>(proc, 0xe8u);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100f2230u>("TargetShield"));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x030ec370u});
    child->setDynamicParamImpl<0x025f3560u>(weapon, key.ptr(), pmf.ptr());
}

void EnemyShieldSearchOrBattle::leave_() {}

void EnemyShieldSearchOrBattle::loadParams_() {
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mNoShieldTargetNearDist_s, "NoShieldTargetNearDist");
    getStaticParam(&mShieldReachDist_s, "ShieldReachDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mNoShieldEquipWpIdx_s, "NoShieldEquipWpIdx");
}

BOTW_EXPORT(0x025f36f4, &EnemyShieldSearchOrBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f204c, &EnemyShieldSearchOrBattle::init_);
BOTW_EXPORT(0x025f2a78, &EnemyShieldSearchOrBattle::calc_);
BOTW_EXPORT(0x025f2dfc, &EnemyShieldSearchOrBattle::leave_);
BOTW_EXPORT(0x025f2e00, &EnemyShieldSearchOrBattle::loadParams_);

} // namespace uking::ai
