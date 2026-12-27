// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossStun.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

void copyRawF32(be<f32>& dst, const void* base, s32 offset) {
    const be<u32> raw(detail::readField<u32>(base, offset));
    std::memcpy(&dst, &raw, sizeof(dst));
}

void normalizeWithEps(sead::Vector3f& v, f32 eps) {
    const f32 x = static_cast<f32>(v.x);
    const f32 y = static_cast<f32>(v.y);
    const f32 z = static_cast<f32>(v.z);
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (len_sq > eps) {
        const f32 inv = detail::invSqrt(len_sq);
        v.x = x * inv;
        v.y = y * inv;
        v.z = z * inv;
    }
}

void ensureTypeInfoInit() {
    if (detail::readGlobal<u32>(0x10488f34u) == 0u) {
        detail::writeGlobal<u32>(0x10488f34u, 1u);
        detail::writeGlobal<u32>(0x10488f38u, 0x1007876cu);
    }
}

} // namespace

bool LastBossStun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489928u, 0x10489924u, 0x1007871cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007870cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100786fcu>>(type);
}

bool LastBossStun::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void LastBossStun::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    ensureTypeInfoInit();
    void* actor = detail::ptrOf(mActor);
    if (!actor || detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10488f38u)) == 0u) {
        detail::setFailed(this);
        return;
    }

    const u16 init_ec8 = detail::readField<u16>(actor, 0xec8);
    if ((init_ec8 & 0x0400u) != 0u) {
        detail::writeField<u16>(actor, 0xec8, static_cast<u16>(init_ec8 & ~0x0400u));
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), detail::globalPtr(0x10078790u), 1,
                              0);
    }

    if (botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)) == nullptr) {
        return;
    }

    mFlag1e = 0;
    mFlag1d = 0;
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x44), detail::ptrOf(mActor));

    const u32 init_ea4 = detail::readField<u32>(actor, 0xea4);
    if ((init_ea4 & 0x04u) != 0u) {
        detail::writeField<u32>(actor, 0xea4, init_ea4 & ~0x04u);
    }

    const u16 mid_ec8 = detail::readField<u16>(actor, 0xec8);
    detail::writeField<u16>(actor, 0xec8, static_cast<u16>((mid_ec8 & ~0x0001u) | 0x0010u));

    const u32 mid_ea4 = detail::readField<u32>(actor, 0xea4);
    detail::writeField<u32>(actor, 0xea4, (mid_ea4 & ~0x40000u) | 0x08u);

    const s32 state = detail::readField<s32>(actor, 0xea0);
    const f32 neg_one = detail::readGlobal<f32>(0x10078780u);
    const volatile f32 init_stun_time = static_cast<f32>(*detail::ptrOf(mStunTime_s));
    f32 stun_time = init_stun_time;
    if (state == 1) {
        mFlag1c = 1;
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787a0u), 0, 0, 0, neg_one);
        const s32 bonus = botw::abi::call<s32>(0x024865a8u);
        stun_time = std::fmaf(static_cast<f32>(bonus),
                              static_cast<f32>(*detail::ptrOf(mAddStunTime_s)), stun_time);
        mTimer = stun_time;
        mMaxTimer = stun_time;
        mField28 = neg_one;
    } else {
        mFlag1c = 0;
        void* res = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        if (res != nullptr && detail::readField<u32>(res, 0x00) == 0u) {
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787b0u), 0, 0, 0, neg_one);
        const auto* ey = detail::globalPtr<sead::Vector3f>(0x10549de8u);
        mVec2c.x = ey->x;
        mVec2c.y = ey->y;
        mVec2c.z = ey->z;

        f32 base_time = static_cast<f32>(*detail::ptrOf(mShockWaveDownTime_s));
        if ((detail::readField<u16>(actor, 0xec8) & 0x0200u) != 0u) {
            base_time = static_cast<f32>(*detail::ptrOf(mStunTime_s));
        }
        mFlag1e = 1;
        const s32 bonus = botw::abi::call<s32>(0x024865a8u);
        stun_time = std::fmaf(static_cast<f32>(bonus),
                              static_cast<f32>(*detail::ptrOf(mAddStunTime_s)), base_time);
        mTimer = stun_time;
        mMaxTimer = stun_time;
        mField28 = neg_one;
    }

    u32 tail_ea4 = detail::readField<u32>(actor, 0xea4);
    if ((tail_ea4 & 0x02u) == 0u) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787bcu), 0, 1, 0, neg_one);
    } else {
        tail_ea4 |= 0x0400u;
        if ((tail_ea4 & 0x04u) != 0u) {
            tail_ea4 &= ~0x04u;
        }
        detail::writeField<u32>(actor, 0xea4, tail_ea4);
        const u16 t_ec8 = detail::readField<u16>(actor, 0xec8);
        detail::writeField<u16>(actor, 0xec8, static_cast<u16>(t_ec8 & ~0x0001u));
        botw::abi::call<void>(0x02476628u, actor);
    }

    mFlag1f = 0;
    const u16 end_ec8 = detail::readField<u16>(actor, 0xec8);
    detail::writeField<u16>(actor, 0xec8, static_cast<u16>(end_ec8 & 0xfcffu));
}

void LastBossStun::calc_() {
    void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (comp == nullptr) {
        detail::setFailed(this);
        return;
    }

    ensureTypeInfoInit();
    void* actor = detail::ptrOf(mActor);
    if (!actor || detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10488f38u)) == 0u) {
        detail::setFailed(this);
        return;
    }

    const u16 cur_ec8 = detail::readField<u16>(actor, 0xec8);
    detail::writeField<u16>(actor, 0xec8, static_cast<u16>(cur_ec8 & 0xfcffu));

    void* res = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    const f32 eps = detail::readGlobal<f32>(0x1007877cu);
    const f32 neg_one = detail::readGlobal<f32>(0x10078780u);

    if (res != nullptr && detail::readField<u32>(res, 0x00) == 0u) {
        if (mFlag1c == 0 && mFlag1d == 0 && mFlag1e != 0) {
            detail::setFinished(this);
            return;
        }
    }

    if (mFlag1c != 0) {
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 0x2fu, 0u, 0u, 0u) != 0u) {
            botw::abi::call<void>(0x0344a3e8u, comp, 1u);
            botw::abi::call<void>(0x0344e840u, comp, detail::readGlobal<f32>(0x100787dcu));
            botw::GuestLocal<be<u32>> zero_arg(0u);
            botw::abi::call<void>(0x0344a898u, comp, zero_arg.ptr());

            copyRawF32(mVec2c.x, comp, 0x40);
            copyRawF32(mVec2c.y, comp, 0x44);
            copyRawF32(mVec2c.z, comp, 0x48);
            normalizeWithEps(mVec2c, eps);

            const f32 ey_scale = detail::readGlobal<f32>(0x100787e0u);
            const auto* ey = detail::globalPtr<sead::Vector3f>(0x10549de8u);
            botw::GuestLocal<sead::Vector3f> scaled_ey;
            scaled_ey->x = static_cast<f32>(ey->x) * ey_scale;
            scaled_ey->y = static_cast<f32>(ey->y) * ey_scale;
            scaled_ey->z = static_cast<f32>(ey->z) * ey_scale;
            botw::abi::call<void>(0x0344a2fcu, comp, scaled_ey.ptr());

            detail::writeField<s32>(actor, 0xea0, 0);
            mFlag1c = 0;
            mFlag1d = 1;

            if (void* sub = botw::abi::call<void*>(0x02b757a8u, detail::ptrOf(mActor));
                sub != nullptr) {
                botw::abi::call<void>(0x0318ac7cu, sub);
                botw::abi::call<void>(0x0318ddb0u, sub);
                botw::abi::call<void>(0x0318e970u, sub);
                botw::abi::call<void>(0x0318ee40u, sub);
            }
        }
    } else if (mFlag1d != 0) {
        botw::GuestLocal<sead::Vector3f> actor_pos;
        copyRawF32(actor_pos->x, actor, 0x204);
        copyRawF32(actor_pos->y, actor, 0x214);
        copyRawF32(actor_pos->z, actor, 0x224);

        botw::GuestLocal<sead::Vector3f> ground_pos;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), ground_pos.ptr());

        const f32 delta = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
        const f32 step = detail::readGlobal<f32>(0x100787dcu) * delta;
        botw::abi::call<void>(0x020077e4u, &mVec2c, detail::globalPtr(0x10549de8u), step);
        normalizeWithEps(mVec2c, eps);

        botw::GuestLocal<sead::Vector3f> diff;
        diff->x = static_cast<f32>(ground_pos->x) - static_cast<f32>(actor_pos->x);
        diff->y = static_cast<f32>(ground_pos->y) - static_cast<f32>(actor_pos->y);
        diff->z = static_cast<f32>(ground_pos->z) - static_cast<f32>(actor_pos->z);
        botw::abi::call<void>(0x037cfcc4u, diff.ptr(), diff.ptr(), &mVec2c);
        normalizeWithEps(*diff, eps);

        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x44), detail::ptrOf(mActor));
        const f32 rot_a = detail::readGlobal<f32>(0x100787e4u);
        const f32 rot_b = detail::readGlobal<f32>(0x100787e8u);
        botw::abi::call<u32>(0x02b7fe28u, detail::fieldPtr(this, 0x44), diff.ptr(), &mVec2c, 1u,
                             rot_a, rot_a, rot_b);
        botw::abi::call<void>(0x0344a2d0u, comp, &mVec2c);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x44), comp);

        const f32 dy = static_cast<f32>(actor_pos->y) - static_cast<f32>(ground_pos->y);
        if (mFlag1e == 0 && dy < detail::readGlobal<f32>(0x100787ecu)) {
            mFlag1d = 0;
            mFlag1e = 1;
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787f8u), 0u, 0u, 0u,
                                  neg_one);
            copyRawF32(mField28, detail::globalPtr(0x10078780u), 0);
            copyRawF32(mMaxTimer, detail::ptrOf(mStunTime_s), 0);
            copyRawF32(mTimer, detail::ptrOf(mStunTime_s), 0);
        }
    } else {
        botw::abi::call<void>(0x02b73a54u, comp, detail::readGlobal<f32>(0x100787f0u));
        botw::abi::call<void>(0x0344afc8u, comp, detail::globalPtr(0x10549dd0u));
    }

    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (mFlag1e != 0 && static_cast<f32>(*detail::ptrOf(mStunTime_s)) - static_cast<f32>(mTimer) >
                            detail::readGlobal<f32>(0x100787f4u)) {
        detail::writeField<u32>(actor, 0xea4, detail::readField<u32>(actor, 0xea4) & ~0x8u);
        if (botw::abi::call<u32>(0x022de568u, this) != 0u) {
            botw::abi::call<void>(0x0344afc8u, comp, detail::globalPtr(0x10549dd0u));
            detail::setFinished(this);
        }
    }

    if (((detail::readField<u32>(actor, 0xea4) >> 1u) & 1u) != 0u) {
        if (mFlag1f != 0) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10078804u), 0u, 1u, 0u,
                                  neg_one);
        }
        mFlag1f = botw::abi::call<u8>(0x03794838u, this, 1u, 0u);
    }
}

void LastBossStun::loadParams_() {
    getStaticParam(&mStunTime_s, "StunTime");
    getStaticParam(&mAddStunTime_s, "AddStunTime");
    getStaticParam(&mShockWaveDownTime_s, "ShockWaveDownTime");
}

void LastBossStun::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10488f34u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_3 & 0xfffffff7u)));
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1007876cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_5 & 0xfffffff7u)));
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x022de1e8, &LastBossStun::enter_);
BOTW_EXPORT(0x022de668, &LastBossStun::calc_);
BOTW_EXPORT(0x022decac, &LastBossStun::leave_);
BOTW_EXPORT(0x022df110, &LastBossStun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022de18c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022de1e0, &LastBossStun::init_);
BOTW_EXPORT(0x022ded3c, &LastBossStun::loadParams_);

} // namespace uking::action
