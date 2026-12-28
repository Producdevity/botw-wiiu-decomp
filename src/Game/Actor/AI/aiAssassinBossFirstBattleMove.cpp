// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstBattleMove.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool AssassinBossFirstBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b42cu, 0x1048b428u, 0x100cdfc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cdfb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cdfa8u>>(type);
}

void AssassinBossFirstBattleMove::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> key_move(sead::SafeString::fromGuestAddr(0x100ce050u));
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x100ce044u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x024efcc8u});

    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_move.ptr()) == 0u) {
        if (botw::abi::call<u32>(0x024ef720u, this) != 0u) {
            void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
            child->setDynamicParamImpl<0x024efe70u>(target_pos, target_key.ptr(), setter.ptr());
        }
    } else {
        if (botw::abi::call<u32>(0x024ef114u, this) != 0u) {
            botw::abi::call<void>(0x0379241cu, &mTimer,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100ce040u>()));
        } else {
            const u32 u_min = static_cast<u32>(static_cast<s32>(mTimerMin));
            const u32 u_max = static_cast<u32>(static_cast<s32>(mTimerMax));
            if (u_min == u_max) {
                mTimer = static_cast<f32>(static_cast<s32>(u_min));
            } else {
                const u32 picked = u_min + globalRandom()->getU32(u_max - u_min);
                mTimer = static_cast<f32>(static_cast<s32>(picked));
            }
        }
        if (botw::abi::call<u32>(0x024ef720u, this) != 0u) {
            botw::GuestLocal<sead::Vector3f> pos_buf;
            botw::abi::call<void>(0x024ef340u, this, pos_buf.ptr());
            child->setDynamicParamImpl<0x024efe70u>(pos_buf.ptr(), target_key.ptr(), setter.ptr());
        }
    }

    if (!aiIsChildChangeable(child))
        return;

    botw::GuestLocal<sead::SafeString> key_move_post(sead::SafeString::fromGuestAddr(0x100ce050u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_move_post.ptr()) == 0u) {
        if (botw::abi::call<u32>(0x024ef114u, this) == 0u) {
            botw::abi::call<void>(0x024ef56cu, this);
        }
    } else if (!(static_cast<f32>(mTimer) >
                 static_cast<f32>(botw::global_at<be<f32>, 0x100cdfecu>()))) {
        botw::abi::call<void>(0x024ef290u, this);
    }
}

void AssassinBossFirstBattleMove::leave_() {}

void AssassinBossFirstBattleMove::loadParams_() {
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mCheckTargetDist_s, "CheckTargetDist");
    getStaticParam(&mTooFarXZ_s, "TooFarXZ");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

bool AssassinBossFirstBattleMove::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AssassinBossFirstBattleMove::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x024f0004, &AssassinBossFirstBattleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024eedf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024ef7ec, &AssassinBossFirstBattleMove::calc_);
BOTW_EXPORT(0x024efbbc, &AssassinBossFirstBattleMove::leave_);
BOTW_EXPORT(0x024efbc0, &AssassinBossFirstBattleMove::loadParams_);

BOTW_EXPORT(0x024f00c0, &AssassinBossFirstBattleMove::isFinished);
BOTW_EXPORT(0x024f00fc, &AssassinBossFirstBattleMove::isFailed);

} // namespace uking::ai
