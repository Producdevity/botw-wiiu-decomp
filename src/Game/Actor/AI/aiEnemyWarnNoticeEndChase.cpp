#include "Game/Actor/AI/aiEnemyWarnNoticeEndChase.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool EnemyWarnNoticeEndChase::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02600b38u, this, heap);
}

void EnemyWarnNoticeEndChase::calc_() {
    const u32 notice_state = botw::abi::call<u32>(0x02600e44u, this);
    if (notice_state != 0u) {
        botw::abi::call<void>(0x026025acu, this, &mTargetPos);
        mTargetActive = static_cast<u8>(botw::abi::call<u32>(0x03396390u, rawPtr(mTargetActor_d)));
    }

    botw::GuestLocal<sead::SafeString> key_chase(sead::SafeString::fromGuestAddr(0x100f4528u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_chase.ptr()) == 0u) {
        botw::abi::call<void>(0x02601b6cu, this);
        return;
    }

    const f32 step = static_cast<f32>(botw::global_at<be<f32>, 0x100f451cu>());
    botw::abi::call<void>(0x0379241cu, &mTimerDC, step);
    const f32 zero_val = static_cast<f32>(botw::global_at<be<f32>, 0x100f4518u>());
    if (static_cast<f32>(mTimerDC) < zero_val) {
        void* actor = rawPtr(mActor);
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0xfdffffffu;
        actor = rawPtr(mActor);
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0xfeffffffu;
    }

    if (notice_state == 0u) {
        botw::abi::call<void>(0x0379241cu, &mTimer60, step);
        botw::abi::call<void>(0x026018ecu, this);
    } else {
        const u32 min_time = static_cast<u32>(static_cast<s32>(mTimerMin64));
        const u32 max_time = static_cast<u32>(static_cast<s32>(mTimerMax68));
        u32 picked = min_time;
        if (min_time != max_time)
            picked += randomU32(globalRandom(), max_time - min_time);
        mTimer60 = static_cast<f32>(static_cast<s32>(picked));
        botw::abi::call<void>(0x026018ecu, this);
    }

    if (mTargetActive == 0u)
        virtualCall<void>(rawPtr(mActor), 0xe8u, 92u, 2u, zero_val);

    auto* child = vcallGetCurrentChild();
    if (virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u) {
        if (botw::abi::call<u32>(0x02601480u, this, notice_state) == 0u) {
            setFinished();
            return;
        }
        botw::abi::call<void>(0x02600bccu, this, 0u);
        return;
    }

    if (virtualCall<u32>(child, 0x0cu, 5u) != 0u &&
        (botw::abi::call<u32>(0x02601480u, this, notice_state) != 0u ||
         botw::abi::call<u32>(0x02601584u, this) != 0u)) {
        botw::abi::call<void>(0x02600bccu, this, 0u);
    }

    botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x100f4530u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x026002dcu});
    child->setDynamicParamImpl<0x0260047cu>(&mTargetPos, key_pos.ptr(), setter.ptr());
}

void EnemyWarnNoticeEndChase::leave_() { botw::abi::call<void>(0x0260210cu, this); }

bool EnemyWarnNoticeEndChase::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyWarnNoticeEndChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048beccu, 0x1048bed0u, 0x100f4508u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bec4u, 0x1048bec8u, 0x100f44f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f44e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f44d8u>>(type);
}

bool EnemyWarnNoticeEndChase::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyWarnNoticeEndChase::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void EnemyWarnNoticeEndChase::loadParams_() { botw::abi::call<void>(0x02602164u, this); }

BOTW_EXPORT(0x025ffb68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02600a98u>);
BOTW_EXPORT(0x025ffbbc, &EnemyWarnNoticeEndChase::init_);
BOTW_EXPORT(0x025ffbf4, &EnemyWarnNoticeEndChase::calc_);
BOTW_EXPORT(0x025ffff4, &EnemyWarnNoticeEndChase::leave_);
BOTW_EXPORT(0x026005c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02600604, &aiPostLeave);
BOTW_EXPORT(0x026006d8, &EnemyWarnNoticeEndChase::isChangeable);
BOTW_EXPORT(0x02600714, &EnemyWarnNoticeEndChase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02600610, &EnemyWarnNoticeEndChase::isFinished);
BOTW_EXPORT(0x02600674, &EnemyWarnNoticeEndChase::isFailed);

BOTW_EXPORT(0x025ffff8, &EnemyWarnNoticeEndChase::loadParams_);

} // namespace uking::ai
