// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyBattle.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyBattle::calc_() {
    if (mHasAttackWaitChild != 0u) {
        if (botw::abi::call<u32>(0x0259683cu, this) == 0u) {
            mHasAttackWaitChild = 0u;
        } else {
            const u32 count = globalRandom()->getU32(5u) + 10u;
            botw::abi::call<void>(0x025966b8u, this, count);
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> primary_key(
            sead::SafeString::fromGuestAddr(0x100e83d8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, primary_key.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> secondary_key(
                sead::SafeString::fromGuestAddr(0x100e83e8u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, secondary_key.ptr()) == 0u)
                return;

            if (aiIsChildFailed(child)) {
                botw::abi::call<void>(0x02596b9cu, this);
                setFailed();
                return;
            }

            botw::abi::call<void>(0x02596b9cu, this);
            if (!*rawPtr(mIsCheckLineReachable_s) ||
                botw::abi::call<u32>(0x02596f00u, this) != 0u) {
                vcallSelf<void, 0x12cu>(this);
                return;
            }
            setFailed();
            return;
        }

        if (!aiIsChildFailed(child) &&
            (!*rawPtr(mIsCheckLineReachable_s) || botw::abi::call<u32>(0x02596f00u, this) != 0u)) {
            if (vcallSelf<u32, 0x154u>(this) == 0u &&
                botw::abi::call<u32>(0x02596710u, this) == 0u) {
                vcallSelf<void, 0x134u>(this);
                return;
            }
            vcallSelf<void, 0x12cu>(this);
            return;
        }
        setFailed();
        return;
    }

    if (aiIsChildChangeable(child)) {
        botw::GuestLocal<sead::SafeString> primary_key(
            sead::SafeString::fromGuestAddr(0x100e83d8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, primary_key.ptr()) != 0u) {
            if (mActor == nullptr) {
                setFailed();
                return;
            }
            if (vcallSelf<u32, 0x14cu>(this) != 0u && vcallSelf<u32, 0x13cu>(this) != 0u) {
                vcallSelf<void, 0x134u>(this);
                return;
            }
        }
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    vcallSelf<void, 0x124u>(this, target_pos.ptr());

    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x100e83ccu));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x02597cb8u});
    child->setDynamicParamImpl<0x02597e80u>(target_pos.ptr(), target_key.ptr(), setter.ptr());
}

void EnemyBattle::loadParams_() {
    getStaticParam(&mRetFrmGrdAtkTimer_s, "RetFrmGrdAtkTimer");
    getStaticParam(&mRetFrmGrdAtkPrcTimer_s, "RetFrmGrdAtkPrcTimer");
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mGlobalNoAtkTimeRnd_s, "GlobalNoAtkTimeRnd");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mDisplayCheckRadius_s, "DisplayCheckRadius");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
    getStaticParam(&mIsCheckLineReachable_s, "IsCheckLineReachable");
}

bool EnemyBattle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100e82a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e8290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e8280u>>(type);
}

bool EnemyBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025964c4, &EnemyBattle::loadParams_);
BOTW_EXPORT(0x02596fac, &EnemyBattle::calc_);

BOTW_EXPORT(0x02597fcc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02598014, &EnemyBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025980d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02902738, &EnemyBattle::isChangeable);

} // namespace uking::ai
