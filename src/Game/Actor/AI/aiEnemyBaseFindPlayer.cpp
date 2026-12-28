// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildNamed(const ksys::act::ai::ActionBase* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

bool isCurrentChildNamedExactOne(const ksys::act::ai::ActionBase* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) == 1u;
}

f32 u32ToFloatBias(u32 value, u32 bias_addr) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(value ^ 0x80000000u);
#if BOTW_GUEST_LAYOUT
    const f64 bias = detail::readGlobal<f64>(bias_addr);
#else
    (void)bias_addr;
    const f64 bias = 4503601774854144.0;
#endif
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

void reloadRandomTimer(EnemyBaseFindPlayer* self, be<f32>& out_timer) {
    const u32 min_val = static_cast<u32>(detail::readField<s32>(self, 0xa4));
    const u32 max_val = static_cast<u32>(detail::readField<s32>(self, 0xa8));
    u32 chosen = min_val;
    if (min_val != max_val) {
        const u32 rnd = botw::abi::call<u32>(0x030c499cu, globalRandom());
        chosen =
            static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(max_val - min_val)) >> 32) +
            min_val;
    }
    out_timer = u32ToFloatBias(chosen, 0x100e7d98u);
}

void updateReturnRestreintFlag(EnemyBaseFindPlayer* self, f32 step, f32 zero) {
    if (!isCurrentChildNamedExactOne(self, 0x100e7e70u)) {
        const u32 flags = detail::readField<u32>(self, 0x7c);
        if ((flags & 2u) != 0u) {
            if (detail::readField<f32>(self, 0x74) > zero)
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(self, 0x74), step);
            else
                detail::writeField<u32>(self, 0x7c, flags & ~3u);
        }
    }
}

void runRestreintOrSearch(EnemyBaseFindPlayer* self, f32 zero) {
    if ((detail::readField<u32>(self, 0x7c) & 4u) != 0u &&
        detail::readField<f32>(self, 0xac) < zero) {
        botw::abi::call<void>(0x02592ff4u, self);
        return;
    }
    botw::abi::call<void>(0x02592850u, self);
}

} // namespace

void EnemyBaseFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mLastPos.x = -100000.0f;
    mLastPos.y = 0.0f;
    mLastPos.z = 0.0f;
    botw::abi::call<void>(0x02591c0cu, this);

    if (botw::abi::call<u32>(0x0294ee18u, rawPtr(mActor)) != 0u)
        botw::abi::call<void>(0x02591abcu, this);

    mLastDist = -1.0f;
    const s32 t0 = *rawPtr(mRetTiredFromTime_s);
    mTiredTimer = t0;
    mTiredTimerMax = t0;
    const s32 t1 = *rawPtr(mRetTiredFromTime_s);
    mRetTiredTimer = t1;
    mRetTiredTimerMax = t1;
    mStateFlags = (static_cast<u32>(mStateFlags) & ~4u) | 8u;

    if (botw::abi::call<u32>(0x0294e318u, rawPtr(mActor)) == 0u) {
        botw::abi::call<void>(0x02591cf0u, this);
        return;
    }

    if (virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u) != nullptr) {
        if (virtualCall<u32>(this, 0x0Cu, 37u) != 0u) {
            botw::abi::call<void>(0x02591c40u, this);
            return;
        }
        if (virtualCall<u32>(this, 0x0Cu, 34u) != 0u) {
            virtualCall<void>(this, 0x0Cu, 39u);
            return;
        }
        if (botw::abi::call<u32>(0x0294ee18u, rawPtr(mActor)) == 1u) {
            botw::abi::call<void>(0x02591cf0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02591e4cu, this) != 0u) {
            botw::abi::call<void>(0x02592850u, this);
            return;
        }
        mStateFlags = static_cast<u32>(mStateFlags) | 1u;
        botw::abi::call<void>(0x02591cf0u, this);
        return;
    }

    if (virtualCall<u32>(this, 0x0Cu, 34u) != 0u) {
        virtualCall<void>(this, 0x0Cu, 39u);
        return;
    }
    botw::abi::call<void>(0x02591cf0u, this);
}

void EnemyBaseFindPlayer::calc_() {
    botw::abi::call<void>(0x02592d98u, this);
    botw::abi::call<void>(0x02592dbcu, this);
    detail::vcallAt<void>(this, 0xc, 0x17c);

    const f32 step = detail::readGlobal<f32>(0x100e7e1cu);
    void* actor = detail::ptrOf(mActor);
    if ((detail::readField<u32>(this, 0x7c) & 4u) != 0u &&
        detail::readField<s32>(detail::ptrOf(mRestreintTime_s), 0x0) > 0) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xac), step);
    }

    const u32 cond_16c = detail::vcallAt<u32>(this, 0xc, 0x16c);
    const f32 zero = detail::readGlobal<f32>(0x100e7d90u);
    if (cond_16c != 0u && detail::readField<f32>(this, 0x78) > zero)
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x78), step);

    if (static_cast<s32>(botw::abi::call<u32>(0x0294ee18u, actor)) != 5) {
        void* target_link = botw::abi::call<void*>(0x0294e3b8u, actor);
        if (botw::abi::call<u32>(0x03396390u, target_link) != 0u &&
            botw::abi::call<u32>(0x02959c2cu, actor) != 0u) {
            if (isCurrentChildNamed(this, 0x100e7ea0u) || isCurrentChildNamed(this, 0x100e7e88u)) {
                aiSetFailed(this);
                return;
            }
            if (isCurrentChildNamed(this, 0x100e7e70u) || isCurrentChildNamed(this, 0x100e7eb0u)) {
                void* comp_39c = detail::readPtr(actor, 0x39c);
                void* sub_78 = detail::readPtr(comp_39c, 0x78);
                void* list_buf = detail::readPtr(sub_78, 0x244);
                if (detail::readField<u32>(sub_78, 0x240) > 2u)
                    list_buf = detail::fieldPtr(list_buf, 0x8);
                void* area_param = detail::readPtr(list_buf, 0x0);
                const f32 radius = detail::readField<f32>(area_param, 0xac);
                if (radius < zero) {
                    const f32 actor_x = detail::readField<f32>(actor, 0x204);
                    const f32 actor_y = detail::readField<f32>(actor, 0x214);
                    const f32 actor_z = detail::readField<f32>(actor, 0x224);
                    botw::GuestLocal<sead::Vector3f> target_pos{};
                    botw::abi::call<void>(0x0379864cu, actor, target_pos.ptr());
                    const f32 dx = actor_x - static_cast<f32>(target_pos->x);
                    const f32 dy = actor_y - static_cast<f32>(target_pos->y);
                    const f32 dz = actor_z - static_cast<f32>(target_pos->z);
                    if (dy < detail::readField<f32>(area_param, 0xcc) &&
                        detail::readField<f32>(area_param, 0xbc) < dy) {
                        aiSetFailed(this);
                        return;
                    }
                    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                    const f32 radius_sq = radius * radius;
                    const f32 dist =
                        (dist_sq > zero) ? (invSqrt(dist_sq) * dist_sq) : (zero * dist_sq);
                    if (dist > radius_sq) {
                        aiSetFailed(this);
                        return;
                    }
                }
            }
        }
    }

    ActionBase* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
        if (isCurrentChildNamed(this, 0x100e7e78u)) {
            if (detail::vcallAt<u32>(this, 0xc, 0x19c) == 0u)
                botw::abi::call<void>(0x02592eb8u, this);
            return;
        }
        if (isCurrentChildNamed(this, 0x100e7ec0u) || isCurrentChildNamed(this, 0x100e7e80u)) {
            if (detail::vcallAt<u32>(this, 0xc, 0x194) == 0u) {
                if (botw::abi::call<u32>(0x02591e4cu, this) == 0u) {
                    detail::vcallAt<void>(this, 0xc, 0x144);
                    return;
                }
                if (static_cast<s32>(botw::abi::call<u32>(0x0294ee18u, actor)) == 1) {
                    botw::abi::call<void>(0x02591abcu, this);
                    botw::abi::call<void>(0x02591cf0u, this);
                    return;
                }
                aiSetFailed(this);
                return;
            }
            detail::vcallAt<void>(this, 0xc, 0x164);
            updateReturnRestreintFlag(this, step, zero);
            return;
        }
        if (isCurrentChildNamed(this, 0x100e7e70u)) {
            if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
                aiSetFailed(this);
                return;
            }
            if (detail::readField<f32>(this, 0xac) > zero) {
                if (detail::vcallAt<u32>(this, 0xc, 0x124, 0u) != 0u ||
                    botw::abi::call<u32>(0x02591ffcu, this) != 0u) {
                    botw::abi::call<void>(0x02591cf0u, this);
                    return;
                }
                botw::abi::call<void>(0x02592850u, this);
                return;
            }
            botw::abi::call<void>(0x02592ff4u, this);
            return;
        }
        if (isCurrentChildNamed(this, 0x100e7eb0u)) {
            if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
                aiSetFailed(this);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x124, 0u) == 0u)
                reloadRandomTimer(this, mTimerA0);
            else
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xa0), step);
            const f32 timer_a0 = detail::readField<f32>(this, 0xa0);
            if (!(timer_a0 > zero) || botw::abi::call<u32>(0x02591ffcu, this) != 0u)
                botw::abi::call<void>(0x02591cf0u, this);
            else
                aiSetFailed(this);
            detail::vcallAt<void>(this, 0xc, 0x164);
            updateReturnRestreintFlag(this, step, zero);
            return;
        }
        if (isCurrentChildNamed(this, 0x100e7ed0u)) {
            if (detail::vcallAt<u32>(this, 0xc, 0x134) == 0u) {
                if (detail::vcallAt<u32>(this, 0xc, 0x11c) != 0u) {
                    detail::vcallAt<void>(this, 0xc, 0x144);
                    return;
                }
                if (botw::abi::call<u32>(0x02591e4cu, this) == 0u) {
                    detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 1u);
                    botw::abi::call<void>(0x02591cf0u, this);
                    return;
                }
                botw::abi::call<void>(0x02592850u, this);
                return;
            }
            if (botw::abi::call<u32>(0x02593208u, this) != 0u &&
                botw::abi::call<u32>(0x02591ffcu, this) != 0u) {
                botw::abi::call<void>(0x02591cf0u, this);
                return;
            }
            if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
                aiSetFailed(this);
                return;
            }
            botw::abi::call<void>(0x02591c40u, this);
            return;
        }

        if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u) {
            if (detail::vcallAt<u32>(this, 0xc, 0x15c) != 0u) {
                aiSetFailed(this);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x11c) != 0u) {
                if (botw::abi::call<u32>(0x0259325cu, this) == 0u)
                    detail::vcallAt<void>(this, 0xc, 0x144);
                else
                    detail::vcallAt<void>(this, 0xc, 0x14c);
                return;
            }
            if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
                aiSetFailed(this);
                detail::vcallAt<void>(this, 0xc, 0x164);
                updateReturnRestreintFlag(this, step, zero);
                return;
            }
            if (isCurrentChildNamed(this, 0x100e7e88u) &&
                detail::vcallAt<u32>(this, 0xc, 0x134) != 0u) {
                botw::abi::call<void>(0x02591c40u, this);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x18c) != 0u)
                return;
            runRestreintOrSearch(this, zero);
            return;
        }

        if (detail::readField<s32>(detail::ptrOf(mSurpriseAttackPer_s), 0x0) > 0 &&
            (detail::readField<u32>(this, 0x7c) & 1u) != 1u &&
            botw::abi::call<u32>(0x025934e0u, this) != 0u) {
            if (botw::abi::call<u32>(0x0259360cu, this) != 0u) {
                botw::abi::call<void>(0x025939c0u, this);
                return;
            }
            detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 1u);
            void* target_pos = botw::abi::call<void*>(0x0294e940u, actor);
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100e7e94u));
            botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x02595f48u});
            child->setDynamicParamImpl<0x02596108u>(target_pos, key.ptr(), pmf.ptr());
            detail::vcallAt<void>(this, 0xc, 0x164);
            updateReturnRestreintFlag(this, step, zero);
            return;
        }

        if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
            aiSetFailed(this);
            return;
        }
        if (isCurrentChildNamed(this, 0x100e7e88u) &&
            detail::vcallAt<u32>(this, 0xc, 0x134) != 0u) {
            botw::abi::call<void>(0x02591c40u, this);
            return;
        }
        if (detail::vcallAt<u32>(this, 0xc, 0x18c) != 0u)
            return;
        runRestreintOrSearch(this, zero);
        return;
    }

    if (detail::vcallAt<u32>(child, 0xc, 0x34) == 0u) {
        detail::vcallAt<void>(this, 0xc, 0x164);
        updateReturnRestreintFlag(this, step, zero);
        return;
    }

    if (botw::abi::call<u32>(0x0294e318u, actor) == 0u) {
        aiSetFailed(this);
        detail::vcallAt<void>(this, 0xc, 0x164);
        updateReturnRestreintFlag(this, step, zero);
        return;
    }

    if (isCurrentChildNamed(this, 0x100e7e70u)) {
        if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
            aiSetFailed(this);
            detail::vcallAt<void>(this, 0xc, 0x164);
            updateReturnRestreintFlag(this, step, zero);
            return;
        }
        if (detail::vcallAt<u32>(this, 0xc, 0x174) != 0u &&
            detail::vcallAt<u32>(this, 0xc, 0x1a4) == 0u) {
            if (detail::vcallAt<u32>(this, 0xc, 0x134) != 0u) {
                botw::abi::call<void>(0x02591c40u, this);
                return;
            }
            if ((detail::readField<u32>(this, 0x7c) & 2u) == 0u) {
                if (botw::abi::call<u32>(0x02591f08u, this) == 0u) {
                    botw::abi::call<void>(0x02591cf0u, this);
                    return;
                }
            } else {
                if (botw::abi::call<u32>(0x02591f08u, this) == 0u &&
                    (botw::abi::call<u32>(0x02591ffcu, this) != 0u ||
                     detail::vcallAt<u32>(this, 0xc, 0x124, 0u) != 0u)) {
                    botw::abi::call<void>(0x02591cf0u, this);
                    return;
                }
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x11c) != 0u) {
                if (botw::abi::call<u32>(0x0259325cu, this) == 0u)
                    detail::vcallAt<void>(this, 0xc, 0x144);
                else
                    detail::vcallAt<void>(this, 0xc, 0x14c);
                return;
            }
            if (!(detail::readField<f32>(this, 0xac) > zero)) {
                botw::abi::call<void>(0x02592ff4u, this);
                return;
            }
            if (!(detail::readField<f32>(this, 0x78) > zero)) {
                if (botw::abi::call<u32>(0x02591ffcu, this) != 0u)
                    botw::abi::call<void>(0x02591cf0u, this);
                return;
            }
        }
        detail::vcallAt<void>(this, 0xc, 0x164);
        updateReturnRestreintFlag(this, step, zero);
        return;
    }

    if (isCurrentChildNamed(this, 0x100e7eb0u)) {
        if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
            aiSetFailed(this);
            return;
        }
        if (detail::vcallAt<u32>(this, 0xc, 0x134) != 0u) {
            botw::abi::call<void>(0x02591c40u, this);
            return;
        }
        if (detail::vcallAt<u32>(this, 0xc, 0x124, 0u) == 0u)
            reloadRandomTimer(this, mTimerA0);
        else
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xa0), step);
        const bool can_return = detail::readBool(*detail::ptrOf(mIsTryingReturnRestreint_a)) &&
                                botw::abi::call<u32>(0x02591ffcu, this) != 0u;
        if (!(detail::readField<f32>(this, 0xa0) > zero) || can_return)
            botw::abi::call<void>(0x02591cf0u, this);
        detail::vcallAt<void>(this, 0xc, 0x164);
        updateReturnRestreintFlag(this, step, zero);
        return;
    }

    if (isCurrentChildNamed(this, 0x100e7e88u)) {
        if (detail::vcallAt<u32>(this, 0xc, 0x134) == 0u) {
            if (botw::abi::call<u32>(0x02593a7cu, this) != 0u) {
                detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 8u);
                detail::vcallAt<void>(this, 0xc, 0x14c);
                detail::vcallAt<void>(this, 0xc, 0x164);
                updateReturnRestreintFlag(this, step, zero);
                return;
            }
            if ((detail::readField<u32>(this, 0x7c) & 1u) != 1u &&
                botw::abi::call<u32>(0x025934e0u, this) != 0u) {
                if (botw::abi::call<u32>(0x0259360cu, this) != 0u) {
                    detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 1u);
                    botw::abi::call<void>(0x025939c0u, this);
                    return;
                }
                detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 1u);
                detail::vcallAt<void>(this, 0xc, 0x164);
                updateReturnRestreintFlag(this, step, zero);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x11c) != 0u) {
                if (botw::abi::call<u32>(0x0259325cu, this) == 0u)
                    detail::vcallAt<void>(this, 0xc, 0x144);
                else
                    detail::vcallAt<void>(this, 0xc, 0x14c);
                return;
            }
        }
        if (detail::vcallAt<u32>(this, 0xc, 0x184) != 0u)
            return;
        detail::vcallAt<void>(this, 0xc, 0x164);
        updateReturnRestreintFlag(this, step, zero);
        return;
    }

    if (isCurrentChildNamed(this, 0x100e7ed0u)) {
        if (detail::vcallAt<u32>(this, 0xc, 0x134) == 0u) {
            if (detail::vcallAt<u32>(this, 0xc, 0x11c) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x144);
                return;
            }
            if (botw::abi::call<u32>(0x02591e4cu, this) == 0u) {
                detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 1u);
                botw::abi::call<void>(0x02591cf0u, this);
                return;
            }
            runRestreintOrSearch(this, zero);
            return;
        }
        if (botw::abi::call<u32>(0x02593208u, this) != 0u &&
            botw::abi::call<u32>(0x02591ffcu, this) != 0u) {
            botw::abi::call<void>(0x02591cf0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
            aiSetFailed(this);
            return;
        }
        detail::vcallAt<void>(this, 0xc, 0x164);
        updateReturnRestreintFlag(this, step, zero);
        return;
    }

    if (isCurrentChildNamed(this, 0x100e7e78u) && botw::abi::call<u32>(0x02593a7cu, this) != 0u) {
        detail::writeField<u32>(this, 0x7c, detail::readField<u32>(this, 0x7c) | 8u);
        detail::vcallAt<void>(this, 0xc, 0x14c);
    }
    detail::vcallAt<void>(this, 0xc, 0x164);
    updateReturnRestreintFlag(this, step, zero);
}

void EnemyBaseFindPlayer::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mSurpriseAttackTime_s, "SurpriseAttackTime");
    getStaticParam(&mSurpriseAttackTimeRand_s, "SurpriseAttackTimeRand");
    getStaticParam(&mRerouteTimeMin_s, "RerouteTimeMin");
    getStaticParam(&mRerouteTimeMax_s, "RerouteTimeMax");
    getStaticParam(&mRestreintTime_s, "RestreintTime");
    getStaticParam(&mRetTiredFromTime_s, "RetTiredFromTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mSwiftAttackVMin_s, "SwiftAttackVMin");
    getStaticParam(&mSwiftAttackVMax_s, "SwiftAttackVMax");
    getStaticParam(&mRestreintTiredDist_s, "RestreintTiredDist");
    getStaticParam(&mForceFirstAttackDist_s, "ForceFirstAttackDist");
    getStaticParam(&mRetForceFirstAttackDist_s, "RetForceFirstAttackDist");
    getStaticParam(&mPathTooLongDist_s, "PathTooLongDist");
    getStaticParam(&mNoSearchFromTiredDist_s, "NoSearchFromTiredDist");
    getAITreeVariable(&mIsTryingReturnRestreint_a, "IsTryingReturnRestreint");
}

bool EnemyBaseFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100e7d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7d20u>>(type);
}

BOTW_EXPORT(0x02592a30, &EnemyBaseFindPlayer::enter_);
BOTW_EXPORT(0x02593bd4, &EnemyBaseFindPlayer::calc_);
BOTW_EXPORT(0x02594ef8, &EnemyBaseFindPlayer::loadParams_);

BOTW_EXPORT(0x02596254, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0259629c, &EnemyBaseFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02596358, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
