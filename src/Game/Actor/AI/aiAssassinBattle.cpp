// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBattle.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

s32 truncF32ToS32(f32 v) {
    if (v >= 2147483648.0f)
        return 0x7fffffff;
    if (v <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    if (!(v == v))
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(v);
}

} // namespace

void AssassinBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag58 = static_cast<u8>((botw::abi::call<u32>(0x024e6b30u, this) ^ 1u) & 0xffu);

    const s32 base = *mTiredTime_s;
    const s32 scaled = truncF32ToS32(static_cast<f32>(base) * 1.2f);
    const s32 lo = (base < scaled) ? base : scaled;
    const s32 hi = (base > scaled) ? base : scaled;
    mTiredMin50 = lo;
    mTiredMax54 = hi;

    const s32 chosen = (lo == hi)
                           ? lo
                           : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(hi - lo)) +
                                              static_cast<u32>(lo));
    mTiredTimer4C = static_cast<f32>(chosen);

    void* actor = rawPtr(mActor);
    void* target_pos = botw::abi::call<void*>(0x0294e940u, actor);
    if (botw::abi::call<u32>(0x02b67ffcu, actor, target_pos, 0u, 3.0f) != 0u) {
        if (botw::abi::call<u32>(0x024e6bd8u, this, 1u) != 0u) {
            botw::abi::call<void>(0x024e6cc4u, this);
            mFlag5A = 0u;
            return;
        }
    }

    if (botw::abi::call<u32>(0x024e6cd4u, this) != 0u)
        botw::abi::call<void>(0x024e6db0u, this);
    else
        botw::abi::call<void>(0x024e6fc0u, this);
    mFlag5A = 0u;
}

void AssassinBattle::calc_() {
    botw::abi::call<void>(0x024e7214u, this);
    mFlag5A = 0u;

    struct ActorLinkBuf {
        u8 flag0{};
        u8 pad1[3]{};
        be<u32> field4{};
        u8 flag8{};
        u8 pad9[3]{};
    };
    BOTW_CHECK_SIZE(ActorLinkBuf, 0x0c);

    botw::GuestLocal<ActorLinkBuf> actor_link{};
    struct LinkGuard {
        ActorLinkBuf* buf;
        ~LinkGuard() { botw::abi::call<void>(0x031f9d70u, buf, 2u); }
    } link_guard{actor_link.ptr()};

    const f32 check_f0 = static_cast<f32>(botw::global_at<be<f32>, 0x100cce1cu>());
    const f32 check_f1 = static_cast<f32>(botw::global_at<be<f32>, 0x100ccde8u>());
    if (const void* const link_slot = botw::abi::call<const void*>(0x0294e3b8u, rawPtr(mActor))) {
        const s32 id = static_cast<s32>(fieldAt<be<s32>>(link_slot, 0x04u));
        u32 check_res = 0u;
        if (id == -1) {
            botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), nullptr);
            check_res = botw::abi::call<u32>(0x030e3370u, actor_link.ptr(), rawPtr(mActor),
                                             check_f0, check_f1);
        } else {
            void* const mgr_id = rawPtr(fieldAt<gptr<void>>(link_slot, 0x00u));
            void* const guard_lock = botw::abi::call<void*>(0x0378d87cu, mgr_id);
            const u32 gen = fieldAt<u8>(link_slot, 0x08u);
            void* resolved = botw::abi::call<void*>(0x0378d8dcu, mgr_id, static_cast<u32>(id), gen);
            if (resolved != nullptr) {
                if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ccd50u;
                }
                if (virtualCall<u32>(resolved, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) ==
                    0u) {
                    resolved = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), resolved);
            }
            if (guard_lock != nullptr) {
                botw::abi::call<void>(0x030bb69cu, guard_lock);
            }
            check_res = botw::abi::call<u32>(0x030e3370u, actor_link.ptr(), rawPtr(mActor),
                                             check_f0, check_f1);
        }
        if (check_res == 0u) {
            mFlag5A = 1u;
        }
    }

    if (botw::abi::call<u32>(0x024e72d0u, this) != 0u || mFlag5A != 0u) {
        botw::abi::call<void>(0x0379241cu, &mTiredTimer4C,
                              static_cast<f32>(botw::global_at<be<f32>, 0x100cce20u>()));
    } else {
        const u32 lo = static_cast<u32>(static_cast<s32>(mTiredMin50));
        const u32 hi = static_cast<u32>(static_cast<s32>(mTiredMax54));
        const u32 chosen = (lo == hi) ? lo : (randomU32(globalRandom(), hi - lo) + lo);
        mTiredTimer4C = static_cast<f32>(static_cast<s32>(chosen));
    }

    {
        botw::GuestLocal<sead::SafeString> child_e24(sead::SafeString::fromGuestAddr(0x100cce24u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_e24.ptr()) != 1u && mFlag58 != 0u &&
            botw::abi::call<u32>(0x024e6b30u, this) != 0u) {
            mFlag58 = 0u;
        }
    }

    ActionBase* const cur_child = vcallGetCurrentChild();
    void* const target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    {
        botw::GuestLocal<sead::SafeString> target_pos_key(
            sead::SafeString::fromGuestAddr(0x100cce2cu));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf{};
        setter_pmf->delta = 0;
        setter_pmf->index = -1;
        setter_pmf->fn_or_vptr_off = 0x024e8254u;
        cur_child->setDynamicParamImpl<0x024e8414u>(target_pos, target_pos_key.ptr(),
                                                    setter_pmf.ptr());
    }

    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x100ccd60u>());
    if (aiIsChildFinished(cur_child) || aiIsChildFailed(cur_child)) {
        if (!(static_cast<f32>(mTiredTimer4C) > zero) || mPad59 != 0u) {
            botw::abi::call<void>(0x024e73dcu, this);
            return;
        }
        {
            botw::GuestLocal<sead::SafeString> child_e38(
                sead::SafeString::fromGuestAddr(0x100cce38u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_e38.ptr()) != 0u) {
                if (botw::abi::call<u32>(0x024e748cu, this) != 0u) {
                    botw::abi::call<void>(0x024e7720u, this);
                    return;
                }
                if (botw::abi::call<u32>(0x024e6cd4u, this) != 0u) {
                    botw::abi::call<void>(0x024e6db0u, this);
                    return;
                }
                botw::abi::call<void>(0x024e6fc0u, this);
                return;
            }
        }
        {
            botw::GuestLocal<sead::SafeString> child_e24(
                sead::SafeString::fromGuestAddr(0x100cce24u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_e24.ptr()) != 0u) {
                if (botw::abi::call<u32>(0x024e748cu, this) != 0u) {
                    botw::abi::call<void>(0x024e7720u, this);
                    return;
                }
                if (botw::abi::call<u32>(0x024e6cd4u, this) != 0u) {
                    botw::abi::call<void>(0x024e6db0u, this);
                    return;
                }
                if (botw::abi::call<u32>(0x024e6bd8u, this, 0u) != 0u) {
                    botw::abi::call<void>(0x024e6cc4u, this);
                    return;
                }
                botw::abi::call<void>(0x024e6fc0u, this);
                return;
            }
        }
        if (botw::abi::call<u32>(0x024e6bd8u, this, 0u) != 0u) {
            mFlag58 = 1u;
            botw::abi::call<void>(0x024e6cc4u, this);
            return;
        }
        botw::abi::call<void>(0x024e6fc0u, this);
        return;
    }

    if (!aiIsChildChangeable(cur_child))
        return;

    {
        botw::GuestLocal<sead::SafeString> child_e38(sead::SafeString::fromGuestAddr(0x100cce38u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_e38.ptr()) != 0u) {
            if (mPad59 != 0u || (!(static_cast<f32>(mTiredTimer4C) > zero) && mFlag5A != 0u)) {
                botw::abi::call<void>(0x024e73dcu, this);
                return;
            }
            if (botw::abi::call<u32>(0x024e748cu, this) != 0u) {
                botw::abi::call<void>(0x024e7720u, this);
                return;
            }
            if (botw::abi::call<u32>(0x024e6cd4u, this) != 0u) {
                botw::abi::call<void>(0x024e6db0u, this);
                return;
            }
            if (mFlag58 == 0u && botw::abi::call<u32>(0x024e77d0u, this) != 0u) {
                mFlag58 = 1u;
                botw::abi::call<void>(0x024e78b0u, this);
                return;
            }
            return;
        }
    }

    bool is_e48 = false;
    {
        botw::GuestLocal<sead::SafeString> child_e48(sead::SafeString::fromGuestAddr(0x100cce48u));
        is_e48 = botw::abi::call<u32>(kAiIsCurrentChild, this, child_e48.ptr()) != 0u;
    }
    const f32 dist_lim = static_cast<f32>(botw::global_at<be<f32>, 0x100ccdc4u>());

    if (is_e48) {
        if (!(static_cast<f32>(mTiredTimer4C) > zero) || mPad59 != 0u) {
            botw::abi::call<void>(0x024e73dcu, this);
            return;
        }
        if (botw::abi::call<u32>(0x024e748cu, this) != 0u) {
            botw::abi::call<void>(0x024e7720u, this);
            return;
        }
        void* const actor = rawPtr(mActor);
        void* const tpos = botw::abi::call<void*>(0x0294e940u, actor);
        if (botw::abi::call<u32>(0x02b67ffcu, actor, tpos, 0u, dist_lim) == 0u) {
            botw::abi::call<void>(0x024e6f10u, this);
            return;
        }
        if (mFlag58 == 0u && botw::abi::call<u32>(0x024e77d0u, this) != 0u) {
            mFlag58 = 1u;
            botw::abi::call<void>(0x024e78b0u, this);
            return;
        }
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> child_e58(sead::SafeString::fromGuestAddr(0x100cce58u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_e58.ptr()) != 0u) {
            if (!(static_cast<f32>(mTiredTimer4C) > zero) || mPad59 != 0u) {
                botw::abi::call<void>(0x024e73dcu, this);
                return;
            }
            void* const actor = rawPtr(mActor);
            void* const tpos = botw::abi::call<void*>(0x0294e940u, actor);
            if (botw::abi::call<u32>(0x02b67ffcu, actor, tpos, 0u, dist_lim) != 0u) {
                botw::abi::call<void>(0x024e6e60u, this);
            }
        }
    }
}

bool AssassinBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3ccu, 0x1048b3c8u, 0x100ccd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ccd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ccd20u>>(type);
}

bool AssassinBattle::init_(sead::Heap* heap) { return true; }

void AssassinBattle::leave_() {}

void AssassinBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mBattleBaseDist_s, "BattleBaseDist");
    getStaticParam(&mFirstAttackResetDist_s, "FirstAttackResetDist");
    getStaticParam(&mBattleDistOutDist_s, "BattleDistOutDist");
    getStaticParam(&mFirstAttackAngle_s, "FirstAttackAngle");
    getStaticParam(&mTiredDist_s, "TiredDist");
    getStaticParam(&mFirstAttackDist_s, "FirstAttackDist");
    getStaticParam(&mNearTiredOffset_s, "NearTiredOffset");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

BOTW_EXPORT(0x024e85a8, &AssassinBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024e6ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e6b28, &AssassinBattle::init_);
BOTW_EXPORT(0x024e7040, &AssassinBattle::enter_);
BOTW_EXPORT(0x024e7960, &AssassinBattle::calc_);
BOTW_EXPORT(0x024e8068, &AssassinBattle::leave_);
BOTW_EXPORT(0x024e806c, &AssassinBattle::loadParams_);

} // namespace uking::ai
