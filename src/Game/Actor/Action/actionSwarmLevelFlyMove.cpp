// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmLevelFlyMove.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

SwarmLevelFlyMove* SwarmLevelFlyMove::construct(SwarmLevelFlyMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SwarmLevelFlyMove*>(detail::allocObject(0x114u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x022e15e8u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100ac640u);
    detail::writeField<u32>(self, 0xd4, 0u);
    detail::writeField<u32>(self, 0xd8, 0u);
    detail::writeField<u32>(self, 0xdc, 0u);
    detail::writeField<u32>(self, 0xe0, 0u);
    detail::writeField<u32>(self, 0xe4, 0x10263a00u);
    detail::writeField<u32>(self, 0xe8, 0x10263910u);

    const u32 init_val = detail::readGlobal<u32>(0x100ac5b0u);
    detail::writeField<u32>(self, 0xec, init_val);
    detail::writeField<u32>(self, 0xf0, init_val);
    detail::writeField<u32>(self, 0xf4, init_val);
    detail::writeField<u8>(self, 0xf8, 1u);
    detail::writeField<u32>(self, 0xfc, init_val);
    detail::writeField<u32>(self, 0x100, init_val);
    detail::writeField<u32>(self, 0x104, init_val);
    detail::writeField<u32>(self, 0x108, init_val);
    detail::writeField<u32>(self, 0x10c, 0u);
    detail::writeField<u32>(self, 0x110, 0u);
    return self;
}

void SwarmLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x022e1ae0u, this, params);

    if (detail::readGlobal<u32>(0x104879bcu) == 0u) {
        detail::writeGlobal<u32>(0x104879bcu, 1u);
        detail::writeGlobal<u32>(0x104879c8u, 0x100ac5a0u);
    }

    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104879c8u)) == 0u) {
        detail::setFailed(this);
        return;
    }

    const f32 min_rate = detail::readField<f32>(detail::ptrOf(mSubAccRateMin_s), 0x0);
    const f32 max_rate = detail::readField<f32>(detail::ptrOf(mSubAccRateMax_s), 0x0);
    if (min_rate > max_rate) {
        detail::setFailed(this);
        return;
    }

    detail::writeField<f32>(this, 0xfc, detail::readGlobal<f32>(0x10549dd0u));
    detail::writeField<f32>(this, 0x100, detail::readGlobal<f32>(0x10549dd4u));
    detail::writeField<f32>(this, 0x104, detail::readGlobal<f32>(0x10549dd8u));
    detail::writeField<f32>(this, 0x108, 5.0f);
    detail::writeField<s32>(this, 0x10c, 5);
    detail::writeField<s32>(this, 0x110, 5);

    s32 count = detail::readField<s32>(actor, 0xe8c);
    for (s32 i = 0; i < count; ++i) {
        const u32 cur_size = detail::readField<u32>(actor, 0xe8c);
        void* buf = detail::readPtr(actor, 0xe90);
        void* elem =
            static_cast<u32>(i) < cur_size ? detail::readPtr(buf, i * 4) : detail::readPtr(buf, 0);
        if (elem != nullptr) {
            const f32 mn = detail::readField<f32>(detail::ptrOf(mSubAccRateMin_s), 0x0);
            const f32 mx = detail::readField<f32>(detail::ptrOf(mSubAccRateMax_s), 0x0);
            const f32 diff = mx - mn;
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            const u32 bits = (rnd >> 9) | 0x3f800000u;
            f32 unit = 0.0f;
            std::memcpy(&unit, &bits, sizeof(unit));
            const f32 acc_rate = std::fmaf(unit - 1.0f, diff, mn);
            detail::writeField<f32>(elem, 0x54, acc_rate);
            count = detail::readField<s32>(actor, 0xe8c);
        }
    }

    detail::writeField<f32>(this, 0xec, 0.0f);
    detail::writeField<f32>(this, 0xf0, 0.0f);
    detail::writeField<f32>(this, 0xf4, 1.0f);
    if (detail::readField<u8>(this, 0xf8) != 0u) {
        const u8 first_ch = detail::readField<u8>(detail::readPtr(this, 0xe4), 0x0);
        const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
        if (first_ch != empty_ch) {
            const f32 frame = detail::readField<f32>(detail::ptrOf(mMaterialAnimFrame_s), 0x0);
            botw::abi::call<void>(0x02b60c84u, actor, detail::fieldPtr(this, 0xe4), frame);
        }
    }
}

void SwarmLevelFlyMove::calc_() {
    botw::abi::call<void>(0x022e297cu, this);

    void* actor = detail::ptrOf(mActor);
    const f32 p0 = detail::readField<f32>(detail::readPtr(this, 0x10), 0x0);
    botw::GuestLocal<sead::Vector3f> out_vec;
    botw::GuestLocal<be<u32>> out_hit;
    *out_hit = 0u;

    const u32 move_res = botw::abi::call<u32>(0x02b5ffdcu, actor, &*out_vec,
                                              detail::fieldPtr(this, 0xfc), &*out_hit, 0u, p0);

    bool use_out_vec = false;
    if (static_cast<u32>(*out_hit) == 0u) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x108), -1.0f);
        use_out_vec = detail::readField<f32>(this, 0x108) > 0.0f;
    } else {
        const s32 min_v = detail::readField<s32>(this, 0x10c);
        const s32 max_v = detail::readField<s32>(this, 0x110);
        f32 timer_val;
        if (min_v == max_v) {
            timer_val = static_cast<f32>(min_v);
        } else {
            const u32 diff = static_cast<u32>(max_v) - static_cast<u32>(min_v);
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            const u32 hi = static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(diff)) >> 32);
            timer_val = static_cast<f32>(static_cast<s32>(hi + static_cast<u32>(min_v)));
        }
        detail::writeField<f32>(this, 0x108, timer_val);
        use_out_vec = timer_val > 0.0f;
    }

    if (use_out_vec) {
        detail::writeField<f32>(this, 0xfc, static_cast<f32>(out_vec->x));
        detail::writeField<f32>(this, 0x100, static_cast<f32>(out_vec->y));
        detail::writeField<f32>(this, 0x104, static_cast<f32>(out_vec->z));
    } else {
        detail::writeField<f32>(this, 0xfc, detail::readGlobal<f32>(0x10549dd0u));
        detail::writeField<f32>(this, 0x100, detail::readGlobal<f32>(0x10549dd4u));
        detail::writeField<f32>(this, 0x104, detail::readGlobal<f32>(0x10549dd8u));
    }

    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 az = detail::readField<f32>(actor, 0x224);
    botw::GuestLocal<sead::Vector3f> target_pos;
    detail::vcallAt<void>(this, 0x0c, 0x114, &*target_pos);

    f32 dx = static_cast<f32>(target_pos->x) - ax;
    f32 dy = 0.0f;
    f32 dz = static_cast<f32>(target_pos->z) - az;
    const f32 dlen_sq = std::fmaf(dx, dx, dz * dz);
    if (dlen_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(dlen_sq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    botw::GuestLocal<sead::Vector3f> fwd;
    fwd->x = detail::readField<f32>(actor, 0x200);
    fwd->y = detail::readField<f32>(actor, 0x210);
    fwd->z = detail::readField<f32>(actor, 0x220);

    botw::GuestLocal<sead::Vector3f> grav;
    botw::abi::call<void>(0x02b6659cu, &*grav, actor);

    f32 nx = -static_cast<f32>(grav->x);
    f32 ny = -static_cast<f32>(grav->y);
    f32 nz = -static_cast<f32>(grav->z);
    const f32 glen_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    f32 glen = glen_sq;
    if (glen_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(glen_sq);
        nx *= inv;
        ny *= inv;
        nz *= inv;
        glen = glen_sq * inv;
    }
    if (glen < 1.1920928955078125e-07f) {
        nx = detail::readGlobal<f32>(0x10549de8u);
        ny = detail::readGlobal<f32>(0x10549decu);
        nz = detail::readGlobal<f32>(0x10549df0u);
    }

    botw::GuestLocal<sead::Vector3f> up;
    up->x = nx;
    up->y = ny;
    up->z = nz;
    botw::abi::call<void>(0x037cfcc4u, &*fwd, &*fwd, &*up);

    f32 fx = static_cast<f32>(fwd->x);
    f32 fy = static_cast<f32>(fwd->y);
    f32 fz = static_cast<f32>(fwd->z);
    const f32 flen_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (flen_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(flen_sq);
        fx *= inv;
        fy *= inv;
        fz *= inv;
    }

    bool aligned = false;
    if (detail::vcallAt<u32>(this, 0x0c, 0x10c) != 0u) {
        aligned = true;
    } else {
        const f32 dot = std::fmaf(fz, dz, fx * dx + fy * dy);
        const f32 cos_val = botw::abi::call<f32>(0x04210d48u, 0.7853981852531433f);
        if (!(dot < cos_val))
            aligned = true;
    }

    if (move_res == 0u && aligned) {
        const f32 ignore_time =
            static_cast<f32>(detail::readField<s32>(detail::ptrOf(mIgnoreSensorTime_s), 0x0));
        if (!(detail::readField<f32>(this, 0xec) < ignore_time)) {
            detail::setFailed(this);
            return;
        }
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xec));
    botw::abi::call<void>(0x02b6030cu, actor, detail::globalPtr(0x10549de8u));
}

bool SwarmLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa6cu, 0x1048aa70u, 0x100ac550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x100ac540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac520u>>(type);
}

bool SwarmLevelFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e192cu, this, heap);
}
void SwarmLevelFlyMove::leave_() { botw::abi::tail_call<void>(0x022e2a1cu, this); }

void SwarmLevelFlyMove::loadParams_() {
    botw::abi::call<void>(0x022e2a7cu, this);
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
}

BOTW_EXPORT(0x0240c968, &SwarmLevelFlyMove::construct);
BOTW_EXPORT(0x0240cb2c, &SwarmLevelFlyMove::enter_);
BOTW_EXPORT(0x0240cd78, &SwarmLevelFlyMove::calc_);
BOTW_EXPORT(0x0240d254, &SwarmLevelFlyMove::loadParams_);
BOTW_EXPORT(0x0240cb28, &SwarmLevelFlyMove::init_);
BOTW_EXPORT(0x0240d250, &SwarmLevelFlyMove::leave_);
BOTW_EXPORT(0x0240cad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x0240d678, &SwarmLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
