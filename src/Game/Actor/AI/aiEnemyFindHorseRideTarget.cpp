// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFindHorseRideTarget.h"
#include <algorithm>
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

bool EnemyFindHorseRideTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcc4u, 0x1048bcc0u, 0x100eaaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eaa90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eaa80u>>(type);
}

bool EnemyFindHorseRideTarget::init_(sead::Heap* heap) { return true; }

void EnemyFindHorseRideTarget::leave_() {}

void EnemyFindHorseRideTarget::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mChaseTime_s, "ChaseTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mAttackTargetSpeed_s, "AttackTargetSpeed");
    getStaticParam(&mReChaseDist_s, "ReChaseDist");
}

void EnemyFindHorseRideTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr s32 kTimeRange = 5;
    constexpr u32 kChangeToFind = 0x025aa194u;
    (void)params;
    const s32 time = *mLostTimer_s;
    const s32 other_time = time + kTimeRange;
    const s32 min_time = std::min(time, other_time);
    const s32 max_time = std::max(time, other_time);
    mLostTimeMin = min_time;
    mLostTimeMax = max_time;
    const u32 extra =
        min_time != max_time
            ? uking::actor::globalRandom()->getU32(static_cast<u32>(max_time - min_time))
            : 0;
    mLostTimer = static_cast<f32>(static_cast<s32>(extra) + min_time);
    mChaseTimer = static_cast<f32>(
        static_cast<s32>(uking::actor::globalRandom()->getU32(kTimeRange)) + *mChaseTime_s);
    botw::abi::call<void>(kChangeToFind, this);
}

void EnemyFindHorseRideTarget::calc_() {
    botw::abi::call<void>(0x029507ecu, uking::actor::detail::ptrOf(mActor));
    const f32 step = static_cast<f32>(botw::global_at<be<f32>, 0x100eab30u>());
    botw::abi::call<void>(0x0379241cu, &mChaseTimer, step);
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x100eaab0u>());

    const u32 flags = static_cast<u32>(mFlags68);
    if (((flags >> 1) & 1u) != 0u) {
        if (static_cast<f32>(mTimer64) > zero) {
            botw::abi::call<void>(0x0379241cu, &mTimer64, step);
        } else {
            mFlags68 = flags & ~3u;
        }
    }

    auto* child = vcallGetCurrentChild();
    const u32 friend_res = botw::abi::call<u32>(0x025aa3b8u, this);
    if (friend_res != 0u) {
        botw::abi::call<void>(0x0379241cu, &mLostTimer, step);
    } else {
        const u32 min_time = static_cast<u32>(static_cast<s32>(mLostTimeMin));
        const u32 max_time = static_cast<u32>(static_cast<s32>(mLostTimeMax));
        if (min_time == max_time) {
            mLostTimer = static_cast<f32>(static_cast<s32>(min_time));
        } else {
            const u32 extra = uking::actor::globalRandom()->getU32(max_time - min_time);
            mLostTimer = static_cast<f32>(static_cast<s32>(extra + min_time));
        }

        void* vec_ptr = botw::abi::call<void*>(0x0294e940u, uking::actor::detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x100eab44u>());
        ksys::act::ai::GhsPmf pmf{};
        pmf.delta = 0;
        pmf.index = -1;
        pmf.fn_or_vptr_off = 0x025ab2f8u;

        ksys::act::ai::ActionBase* node = child;
        while (true) {
            if (node->mFlags.isOn(Flag_80)) {
                const s32 count = node->vcallGetNumChildren();
                for (s32 i = 0; i < count; ++i) {
                    ksys::act::ai::ActionBase* sub = node->vcallGetChild(i);
                    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(pmf);
                    botw::abi::call<void>(0x025ab4b8u, sub, vec_ptr, key.ptr(), pmf_copy.ptr());
                }
                break;
            }
            botw::abi::call<void>(0x025ab2f8u, &node->mParams, vec_ptr, key.ptr());
            if (node->mFlags.isOff(Flag_DynamicParamChild))
                break;
            node = node->vcallGetCurrentChild();
            if (!node)
                break;
        }
    }

    auto try_surprise_attack = [this]() -> bool {
        if ((static_cast<u32>(mFlags68) & 1u) != 0u ||
            botw::abi::call<u32>(0x025aa718u, this) == 0u) {
            return false;
        }
        const u32 roll = uking::actor::globalRandom()->getU32(100u);
        if (static_cast<s32>(roll) < static_cast<s32>(*mSurpriseAttackPer_s)) {
            const u32 anim_roll = uking::actor::globalRandom()->getU32(0x18u);
            void* mgr = uking::actor::detail::readGlobalPtr(0x1046378cu);
            if (botw::abi::call<u32>(0x02a26484u, uking::actor::detail::fieldPtr(mgr, 0x3d0),
                                     uking::actor::detail::ptrOf(mActor),
                                     anim_roll + 0x78u) != 0u) {
                botw::abi::call<void>(0x025aa7d0u, this);
                return true;
            }
        }
        mFlags68 = static_cast<u32>(mFlags68) | 1u;
        return false;
    };

    if (child->callVirtual<bool>(0x2cu) || child->callVirtual<bool>(0x24u)) {
        if (!(static_cast<f32>(mLostTimer) > zero)) {
            setFailed();
            return;
        }
        botw::GuestLocal<sead::SafeString> chase_key(
            botw::global_ptr_at<const char, 0x100eab50u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, chase_key.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x025aa4c4u, this) != 0u) {
                botw::abi::call<void>(0x025aa570u, this);
            } else {
                setFailed();
            }
            return;
        }
        botw::GuestLocal<sead::SafeString> find_key(botw::global_ptr_at<const char, 0x100eab34u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, find_key.ptr()) != 0u) {
            botw::abi::call<void>(0x025aa194u, this);
            return;
        }
        if (botw::abi::call<u32>(0x025aa4c4u, this) != 0u) {
            botw::abi::call<void>(0x025aa570u, this);
        } else {
            botw::abi::call<void>(0x025aa668u, this);
        }
        return;
    }

    if (!child->callVirtual<bool>(0x34u))
        return;
    if (!(static_cast<f32>(mLostTimer) > zero)) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::SafeString> approach_key(botw::global_ptr_at<const char, 0x100eab3cu>());
    if (botw::abi::call<u32>(0x037b82e8u, this, approach_key.ptr()) != 0u) {
        if (botw::abi::call<u32>(0x025aa4c4u, this) != 0u) {
            botw::abi::call<void>(0x025aa570u, this);
            return;
        }
        if (botw::abi::call<u32>(0x025aa718u, this) != 0u) {
            try_surprise_attack();
            return;
        }
        if (botw::abi::call<u32>(0x025aa880u, this) != 0u && static_cast<f32>(mChaseTimer) < zero) {
            botw::abi::call<void>(0x025aa668u, this);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> chase_key(botw::global_ptr_at<const char, 0x100eab50u>());
    if (botw::abi::call<u32>(0x037b82e8u, this, chase_key.ptr()) == 0u)
        return;
    if (botw::abi::call<u32>(0x025aa4c4u, this) != 0u) {
        botw::abi::call<void>(0x025aa570u, this);
        return;
    }
    if (botw::abi::call<u32>(0x025aa718u, this) != 0u && try_surprise_attack())
        return;
    if (botw::abi::call<u32>(0x025aa880u, this) != 0u) {
        mChaseTimer = static_cast<f32>(static_cast<s32>(uking::actor::globalRandom()->getU32(5u)) +
                                       *mChaseTime_s);
        botw::abi::call<void>(0x025aa194u, this);
    }
}

BOTW_EXPORT(0x025ab64c, &EnemyFindHorseRideTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025aa138, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025aa18c, &EnemyFindHorseRideTarget::init_);
BOTW_EXPORT(0x025ab0cc, &EnemyFindHorseRideTarget::leave_);
BOTW_EXPORT(0x025ab0d0, &EnemyFindHorseRideTarget::loadParams_);
BOTW_EXPORT(0x025aa244, &EnemyFindHorseRideTarget::enter_);
BOTW_EXPORT(0x025aaa18, &EnemyFindHorseRideTarget::calc_);

} // namespace uking::ai
