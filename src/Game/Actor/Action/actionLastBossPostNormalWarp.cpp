// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossPostNormalWarp.h"

#include "Game/Actor/Action/actionCommon.h"
#include <cmath>
#include <cstring>

namespace uking::action {

namespace {

struct AnimDurationQuery {
    explicit AnimDurationQuery(const char* str) : name(str) {}
    sead::SafeString name;
    be<f32> out_duration{};
    be<u32> pad{};
};
BOTW_CHECK_OFFSET(AnimDurationQuery, out_duration, 0x8);
BOTW_CHECK_SIZE(AnimDurationQuery, 0x10);

} // namespace

void LastBossPostNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 zero = detail::readGlobal<f32>(0x10077e30u);
    const f32 wait_time = static_cast<f32>(*detail::ptrOf(mWaitTime_s));
    const f32 neg_one = detail::readGlobal<f32>(0x10077e40u);

    if (wait_time == zero) {
        detail::writeField<u32>(this, 0x40, detail::readGlobal<u32>(0x10077e30u));
        detail::writeField<u32>(this, 0x44, detail::readGlobal<u32>(0x10077e30u));
        detail::writeField<u32>(this, 0x48, detail::readGlobal<u32>(0x10077e40u));
    } else {
        const u32 rand_u32 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        const u32 bits = (rand_u32 >> 9) | 0x3f800000u;
        f32 unit_f = 0.0f;
        std::memcpy(&unit_f, &bits, sizeof(unit_f));
        const f32 rand_0_1 = unit_f - detail::readGlobal<f32>(0x10077e3cu);
        const f32 total =
            std::fmaf(rand_0_1, wait_time, static_cast<f32>(*detail::ptrOf(mWaitTime_s)));
        detail::writeField<f32>(this, 0x48, neg_one);
        detail::writeField<f32>(this, 0x40, total);
        detail::writeField<f32>(this, 0x44, total);
    }

    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!body) {
        detail::setFailed(this);
        return;
    }

    if (botw::abi::call<s32>(0x0344a464u, body) != 3) {
        botw::GuestLocal<be<s32>> mode;
        *mode = 3;
        botw::abi::call<void>(0x0344a898u, body, mode.ptr());
    }

    if (detail::readField<u8>(detail::ptrOf(mNoCryAnime_s), 0) == 0u) {
        mASName_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0u, 0u, 0u, neg_one);
    }

    botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0344afc8u, body, detail::globalPtr(0x10549dd0u));

    if (detail::readField<u8>(detail::ptrOf(mIsKeepDisableDraw_d), 0) == 0u) {
        const u32 init_bits = detail::readGlobal<u32>(0x10077e2cu);
        detail::writeField<f32>(this, 0x54, neg_one);
        detail::writeField<u32>(this, 0x3c, init_bits);
        detail::writeField<u32>(this, 0x50, init_bits);
        detail::writeField<u32>(this, 0x4c, init_bits);

        botw::GuestLocal<AnimDurationQuery> query(botw::global_ptr_at<const char, 0x10263a00u>());
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 8u, query.ptr(), 0u, 0u) !=
            0u) {
            botw::abi::call<void>(0x02476efcu, detail::ptrOf(mActor), 0u, 1u);
            const u32 dur_bits = detail::readField<u32>(query.ptr(), 0x8);
            detail::writeField<f32>(this, 0x54, neg_one);
            detail::writeField<u32>(this, 0x50, dur_bits);
            detail::writeField<u32>(this, 0x4c, dur_bits);
            detail::writeField<u32>(this, 0x3c, dur_bits);
        }
    }

    detail::writeField<u8>(this, 0x38, detail::readField<u8>(detail::ptrOf(mNoCryAnime_s), 0));
    if (detail::readField<u8>(detail::ptrOf(mIsTurnToTarget_s), 0) == 0u) {
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x029508d8u, detail::ptrOf(mActor));
    }
}

void LastBossPostNormalWarp::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const f32 zero = detail::readGlobal<f32>(0x10077e30u);

    if (detail::readField<u8>(detail::ptrOf(mIsTurnToTarget_s), 0) != 0u && body != nullptr) {
        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x58), detail::ptrOf(mActor));
        void* target_ptr = botw::abi::call<void*>(0x02b62a40u);
        botw::GuestLocal<sead::Vector3f> target_pos;
        detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(target_ptr, 0x0));
        detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(target_ptr, 0x4));
        detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(target_ptr, 0x8));

        auto* actor = detail::ptrOf(mActor);
        const f32 dx = static_cast<f32>(target_pos->x) - detail::readField<f32>(actor, 0x204);
        const f32 dz = static_cast<f32>(target_pos->z) - detail::readField<f32>(actor, 0x224);
        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = dx;
        dir->y = zero;
        dir->z = dz;
        const f32 len_sq = std::fmaf(dx, dx, dz * dz);
        if (len_sq > zero) {
            const f32 half = detail::readGlobal<f32>(0x10077e44u);
            const f32 three = detail::readGlobal<f32>(0x10077e48u);
            const f64 est = 1.0 / std::sqrt(static_cast<f64>(len_sq));
            const f32 est_sq = static_cast<f32>(est * est);
            const f32 half_est = static_cast<f32>(est) * half;
            const f32 inv_len = -std::fmaf(est_sq, len_sq, -three) * half_est;
            dir->x = dx * inv_len;
            dir->y = zero * inv_len;
            dir->z = dz * inv_len;
        }

        botw::abi::call<void>(
            0x02b7fe28u, detail::fieldPtr(this, 0x58), dir.ptr(), detail::globalPtr(0x10549de8u),
            1u, detail::readGlobal<f32>(0x10077e4cu), detail::readGlobal<f32>(0x10077e50u), zero);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x58), body);
        botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), target_pos.ptr());
    }

    const f32 neg_one = detail::readGlobal<f32>(0x10077e40u);
    if (detail::readField<u8>(detail::ptrOf(mIsKeepDisableDraw_d), 0) == 0u) {
        botw::GuestLocal<AnimDurationQuery> query(botw::global_ptr_at<const char, 0x10263a00u>());
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 8u, query.ptr(), 0u, 0u) !=
            0u) {
            botw::abi::call<void>(0x02476efcu, detail::ptrOf(mActor), 0u, 1u);
            const u32 dur_bits = detail::readField<u32>(query.ptr(), 0x8);
            detail::writeField<f32>(this, 0x54, neg_one);
            detail::writeField<u32>(this, 0x50, dur_bits);
            detail::writeField<u32>(this, 0x4c, dur_bits);
            detail::writeField<u32>(this, 0x3c, dur_bits);
        }

        if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 8u, 0u, 0u, 0u) != 0u) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x4c));
            const f32 ratio =
                detail::readField<f32>(this, 0x4c) / detail::readField<f32>(this, 0x3c);
            const u8 sync_flag = detail::readField<u8>(detail::ptrOf(mIsPartsWarpEffectSync_d), 0);
            detail::vcallAt<void>(this, 0xc, 0x10c, detail::ptrOf(mActor),
                                  static_cast<u32>(sync_flag), ratio);
        } else if (botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 8u, 0u, 0u, 0u) != 0u) {
            botw::GuestLocal<sead::SafeString> key1(botw::global_ptr_at<const char, 0x10077e5cu>());
            if (void* p1 = botw::abi::call<void*>(
                    0x03171cd8u, detail::readPtr(detail::ptrOf(mActor), 0x3d0), key1.ptr());
                p1 != nullptr) {
                botw::abi::call<void>(0x031707ccu, p1);
            }
            botw::GuestLocal<sead::SafeString> key2(botw::global_ptr_at<const char, 0x10077e54u>());
            if (void* p2 = botw::abi::call<void*>(
                    0x03171cd8u, detail::readPtr(detail::ptrOf(mActor), 0x3d0), key2.ptr());
                p2 != nullptr) {
                botw::abi::call<void>(0x031707ccu, p2);
            }
            detail::vcallAt<void>(this, 0xc, 0x104);
            auto* actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x364,
                                    detail::readField<u32>(actor, 0x364) & 0xfffeffffu);
        }
    }

    if (detail::readField<u8>(this, 0x38) == 0u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u) {
            return;
        }
        if (detail::readField<u8>(this, 0x38) == 0u &&
            botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::writeField<u8>(this, 0x38, 1u);
            if (static_cast<f32>(*detail::ptrOf(mWaitTime_s)) <= zero) {
                detail::setFinished(this);
            } else {
                botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10077e64u), 0u, 0u, 0u,
                                      neg_one);
            }
        }
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x40));
    if (detail::readGlobal<f32>(0x10077e34u) < detail::readField<f32>(this, 0x40)) {
        return;
    }

    if (detail::readField<u8>(detail::ptrOf(mIsCheckDistFromTarget_s), 0) != 0u) {
        auto* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> pos;
        detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
        detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
        detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), detail::ptrOf(mTargetPos_d));
        if (!(dist < detail::readGlobal<f32>(0x10077e38u))) {
            detail::setFailed(this);
            return;
        }
    }
    detail::setFinished(this);
}

void LastBossPostNormalWarp::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoCryAnime_s, "NoCryAnime");
    getStaticParam(&mIsTurnToTarget_s, "IsTurnToTarget");
    getStaticParam(&mIsCheckDistFromTarget_s, "IsCheckDistFromTarget");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossPostNormalWarp::init_(sead::Heap* heap) { return true; }

bool LastBossPostNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898f8u, 0x104898f4u, 0x10077ddcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077dccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077dbcu>>(type);
}

BOTW_EXPORT(0x022d8b50, &LastBossPostNormalWarp::enter_);
BOTW_EXPORT(0x022d8dac, &LastBossPostNormalWarp::calc_);
BOTW_EXPORT(0x022d931c, &LastBossPostNormalWarp::loadParams_);

BOTW_EXPORT(0x022d8930, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d8b48, &LastBossPostNormalWarp::init_);
BOTW_EXPORT(0x022da0bc, &LastBossPostNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
