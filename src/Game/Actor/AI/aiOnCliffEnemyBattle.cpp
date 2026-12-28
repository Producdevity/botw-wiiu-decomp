// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOnCliffEnemyBattle.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void OnCliffEnemyBattle::loadParams_() {
    getStaticParam(&mLostCounter_s, "LostCounter");
    getStaticParam(&mAttackDist_s, "AttackDist");
    getStaticParam(&mAttackAngleH_s, "AttackAngleH");
    getStaticParam(&mAttackAngleVMax_s, "AttackAngleVMax");
    getStaticParam(&mAttackAngleVMin_s, "AttackAngleVMin");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
}

bool OnCliffEnemyBattle::init_(sead::Heap* heap) { return true; }

void OnCliffEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 count = *mLostCounter_s;
    const s32 scaled = static_cast<s32>(static_cast<f32>(count) * 1.100000023841858f);
    mLostCounterMin = count < scaled ? count : scaled;
    mLostCounterMax = count > scaled ? count : scaled;
    botw::abi::call<void>(0x027e12bcu, this);
}

void OnCliffEnemyBattle::calc_() {
    const s32 alert_state = botw::abi::call<s32>(0x0294ee18u, rawPtr(mActor));
    if (alert_state == 2 || alert_state == 5) {
        const u32 u_min = static_cast<u32>(static_cast<s32>(mLostCounterMin));
        const u32 u_max = static_cast<u32>(static_cast<s32>(mLostCounterMax));
        if (u_min == u_max) {
            mLostTimer = static_cast<f32>(static_cast<s32>(u_min));
        } else {
            const u32 picked = u_min + globalRandom()->getU32(u_max - u_min);
            mLostTimer = static_cast<f32>(static_cast<s32>(picked));
        }
    } else {
        botw::abi::call<void>(0x0379241cu, &mLostTimer,
                              static_cast<f32>(botw::global_at<be<f32>, 0x101353b4u>()));
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x10135390u>());
    void* target_pos = nullptr;

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        if (aiIsChildChangeable(child)) {
            if (!(static_cast<f32>(mLostTimer) > threshold)) {
                setFailed();
                return;
            }
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101353d8u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u &&
                botw::abi::call<u32>(0x027e1450u, this) != 0u) {
                botw::abi::call<void>(0x027e1524u, this);
            }
        }
        target_pos = botw::abi::call<void*>(0x0294ecd8u, rawPtr(mActor));
    } else {
        if (!(static_cast<f32>(mLostTimer) > threshold)) {
            setFailed();
            return;
        }
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101353d0u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) == 0u) {
            setFailed();
        } else {
            if (mActor != nullptr) {
                const u32 interval = botw::abi::call<u32>(
                    0x02001e54u, reinterpret_cast<u8*>(rawPtr(mActor)) + 0xa84u,
                    static_cast<f32>(*rawPtr(mAttackIntervalIntensity_s)));
                botw::abi::call<void>(0x027e13f8u, this, interval);
            }
            botw::abi::call<void>(0x027e12bcu, this);
        }
        target_pos = botw::abi::call<void*>(0x0294ecd8u, rawPtr(mActor));
    }

    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x101353e0u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x027e1f1cu});
    child->setDynamicParamImpl<0x027e20dcu>(target_pos, target_key.ptr(), setter.ptr());
}

void OnCliffEnemyBattle::leave_() {}

bool OnCliffEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf70u, 0x1048cf6cu, 0x10135340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135320u>>(type);
}

BOTW_EXPORT(0x027e19b4, &OnCliffEnemyBattle::loadParams_);

BOTW_EXPORT(0x027e1260, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e12b4, &OnCliffEnemyBattle::init_);
BOTW_EXPORT(0x027e136c, &OnCliffEnemyBattle::enter_);
BOTW_EXPORT(0x027e15d4, &OnCliffEnemyBattle::calc_);
BOTW_EXPORT(0x027e19b0, &OnCliffEnemyBattle::leave_);
BOTW_EXPORT(0x027e2228, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e2270, &OnCliffEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
