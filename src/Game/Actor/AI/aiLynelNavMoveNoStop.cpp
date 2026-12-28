#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLynelNavMoveNoStop.h"

namespace uking::ai {

void LynelNavMoveNoStop::calc_() {
    auto* child = vcallGetCurrentChild();
    const bool child_ended = aiIsChildFinished(child) || aiIsChildFailed(child);
    if (child_ended) {
        if (botw::abi::call<u32>(0x02744f64u, this) != 0u) {
            botw::abi::call<void>(0x02744b50u, this);
            aiSetFinished(this);
            return;
        }
        if (vcallSelf<u32, 0x11cu>(this) == 0u && botw::abi::call<u32>(0x02745000u, this) != 0u) {
            botw::abi::call<void>(0x02744b50u, this);
            aiSetFailed(this);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x10122828u>("直進"))) {
            if (botw::abi::call<u32>(0x02745054u, this) == 0u) {
                botw::abi::call<void>(0x02744b50u, this);
                aiSetFailed(this);
            } else {
                botw::abi::call<void>(0x027450e0u, this);
            }
            return;
        }
        if (botw::abi::call<u32>(0x02b66eecu, rawPtr(mActor), rawPtr(mTargetPos_d), 0u, -1) != 0u) {
            botw::abi::call<void>(0x02744e3cu, this);
            return;
        }
        botw::abi::call<void>(0x02744b50u, this);
        aiSetFailed(this);
        return;
    }

    if (!aiIsChildChangeable(child)) {
        botw::abi::call<void>(0x02745540u, this);
        botw::abi::call<void>(0x027455a4u, this);
        return;
    }

    if (botw::abi::call<u32>(0x02744f64u, this) != 0u) {
        botw::abi::call<void>(0x02744b50u, this);
        aiSetFinished(this);
        return;
    }

    const bool is_straight = aiIsCurrentChildRaw(this, rodataStr<0x10122828u>("直進"));
    const u32 reach =
        botw::abi::call<u32>(0x02b66eecu, rawPtr(mActor), rawPtr(mTargetPos_d), 0u, -1);
    if (is_straight) {
        if (reach != 0u) {
            botw::abi::call<void>(0x02745540u, this);
            botw::abi::call<void>(0x027455a4u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02745054u, this) == 0u) {
            if (botw::abi::call<u32>(0x02745188u, this) != 0u) {
                aiSetFailed(this);
                return;
            }
            botw::abi::call<void>(0x02745540u, this);
            botw::abi::call<void>(0x027455a4u, this);
            return;
        }
        botw::abi::call<void>(0x027450e0u, this);
        return;
    }

    if (reach == 0u) {
        if (botw::abi::call<u32>(0x02745188u, this) != 0u) {
            aiSetFailed(this);
            return;
        }
        botw::abi::call<void>(0x02745540u, this);
        botw::abi::call<void>(0x027455a4u, this);
        return;
    }
    if (botw::abi::call<u32>(0x02745214u, this) == 0u) {
        botw::abi::call<void>(0x02745540u, this);
        botw::abi::call<void>(0x027455a4u, this);
        return;
    }
    botw::abi::call<void>(0x02744e3cu, this);
}

bool LynelNavMoveNoStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb08u, 0x1048cb04u, 0x10122788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122768u>>(type);
}

void LynelNavMoveNoStop::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x027456f8, &LynelNavMoveNoStop::calc_);
BOTW_EXPORT(0x02745a48, &LynelNavMoveNoStop::loadParams_);
BOTW_EXPORT(0x027449a4, (&constructAiZero<LynelNavMoveNoStop, kAiCtor, 0x1012287cu>));
BOTW_EXPORT(0x02744a64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02746334, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02746370, &aiPostLeave);
BOTW_EXPORT(0x0274637c, &LynelNavMoveNoStop::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
