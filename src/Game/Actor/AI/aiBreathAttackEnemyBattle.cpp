// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

} // namespace

void BreathAttackEnemyBattle::calc_() {
    constexpr u32 kKeyWait = 0x100d7240u;
    constexpr u32 kKeyAttack = 0x100d7250u;
    constexpr u32 kKeyTargetPos = 0x100d7234u;

    callVirtual<void>(0x15cu);

    auto* child = vcallGetCurrentChild();
    const bool child_ended =
        child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u;
    if (child_ended) {
        if (isCurrentChildNamed(this, kKeyWait)) {
            if (vcallGetCurrentChild()->callVirtual<u32>(0x24u) != 0u) {
                setFailed();
                return;
            }
            if (callVirtual<u32>(0x13cu) != 0u)
                callVirtual<void>(0x12cu);
            return;
        }
        if (isCurrentChildNamed(this, kKeyAttack)) {
            if (vcallGetCurrentChild()->callVirtual<u32>(0x24u) != 0u) {
                setFailed();
                botw::abi::call<void>(0x0252e338u, this);
                return;
            }
            if (detail::readBool(*detail::ptrOf(mIsEndAfterAttack_s))) {
                setFinished();
                botw::abi::call<void>(0x0252e338u, this);
                return;
            }
            botw::abi::call<void>(0x0252e220u, this);
            botw::abi::call<void>(0x0252e16cu, this);
            botw::abi::call<void>(0x0252e338u, this);
            return;
        }
        return;
    }

    if (vcallGetCurrentChild()->callVirtual<u32>(0x34u) != 0u &&
        isCurrentChildNamed(this, kKeyWait)) {
        if (detail::ptrOf(mActor) == nullptr) {
            setFailed();
            return;
        }
        if (callVirtual<u32>(0x13cu) != 0u) {
            callVirtual<void>(0x12cu);
            return;
        }
    }

    botw::GuestLocal<sead::Vector3f> target_pos{};
    botw::abi::call<void>(0x0252e010u, this, target_pos.ptr());

    auto* target_child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(kKeyTargetPos));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x0252f488u});
    target_child->setDynamicParamImpl<0x0252f648u>(target_pos.ptr(), target_key.ptr(),
                                                   setter.ptr());
}

void BreathAttackEnemyBattle::loadParams_() {
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mIsEndAfterAttack_s, "IsEndAfterAttack");
    getStaticParam(&mIsDeleteBreath_s, "IsDeleteBreath");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
}

bool BreathAttackEnemyBattle::init_(sead::Heap* heap) { return true; }

bool BreathAttackEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x100d71a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7188u>>(type);
}

BOTW_EXPORT(0x0252e3e0, &BreathAttackEnemyBattle::calc_);
BOTW_EXPORT(0x0252e858, &BreathAttackEnemyBattle::loadParams_);

BOTW_EXPORT(0x0252e008, &BreathAttackEnemyBattle::init_);
BOTW_EXPORT(0x0252f794, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0252f7dc, &BreathAttackEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
