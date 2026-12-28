#include "Game/Actor/AI/aiMoriblinUnarmedBattle.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

} // namespace

void MoriblinUnarmedBattle::calc_() {
    constexpr u32 kKeyWait = 0x10129874u;
    constexpr u32 kKeyChase = 0x1012987cu;
    constexpr u32 kKeyAttack = 0x10129884u;
    constexpr u32 kKeyTargetPos = 0x10129894u;

    auto* child = vcallGetCurrentChild();
    const bool child_ended =
        child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u;
    if (child_ended) {
        if (isCurrentChildNamed(this, kKeyWait) || isCurrentChildNamed(this, kKeyAttack)) {
            botw::abi::call<void>(0x0276ddf4u, this);
            return;
        }
        if (vcallGetCurrentChild()->callVirtual<u32>(0x24u) != 0u) {
            setFailed();
            return;
        }
    }

    if (isCurrentChildNamed(this, kKeyChase)) {
        if (detail::readField<f32>(this, 0x68) > detail::readGlobal<f32>(0x1012984cu))
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x68));

        if (botw::abi::call<u32>(0x0276df70u, this) != 0u) {
            botw::abi::call<void>(0x0276e2d4u, this);
            return;
        }
        botw::abi::call<void>(0x0276e3bcu, this);

        auto* target_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> target_key(
            sead::SafeString::fromGuestAddr(kKeyTargetPos));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x0276f108u});
        target_child->setDynamicParamImpl<0x0276f460u>(detail::ptrOf(mTargetPos_d),
                                                       target_key.ptr(), setter.ptr());

        if (vcallGetCurrentChild()->callVirtual<u32>(0x34u) != 0u) {
            if (botw::abi::call<u32>(0x0276e6c8u, this) != 0u) {
                botw::abi::call<void>(0x0276db40u, this);
                return;
            }
            if (botw::abi::call<u32>(0x0276e7e0u, this) != 0u) {
                setFailed();
                return;
            }
        }
        return;
    }

    if (isCurrentChildNamed(this, kKeyWait)) {
        auto* target_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> target_key(
            sead::SafeString::fromGuestAddr(kKeyTargetPos));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x0276f108u});
        target_child->setDynamicParamImpl<0x0276f460u>(detail::ptrOf(mTargetPos_d),
                                                       target_key.ptr(), setter.ptr());
    }
}

bool MoriblinUnarmedBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool MoriblinUnarmedBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccd8u, 0x1048ccd4u, 0x101297c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10129788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129778u>>(type);
}

void MoriblinUnarmedBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
}

BOTW_EXPORT(0x0276e800, &MoriblinUnarmedBattle::calc_);
BOTW_EXPORT(0x0276ec50, &MoriblinUnarmedBattle::loadParams_);
BOTW_EXPORT(0x0276da30, &MoriblinUnarmedBattle::isChangeable);
BOTW_EXPORT(0x0276f5ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0276f5e8, &aiPostLeave);
BOTW_EXPORT(0x0276f5f4, &MoriblinUnarmedBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
