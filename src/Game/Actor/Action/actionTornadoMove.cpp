// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTornadoMove.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct ActorMtxView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody;
    BOTW_PAD(0xf8, 0x100);
    be<f32> mMtx[3][4];
};
BOTW_CHECK_OFFSET(ActorMtxView, mBody, 0xf4);
BOTW_CHECK_OFFSET(ActorMtxView, mMtx, 0x1f8);

struct Matrix34Buf {
    be<f32> m[12]{};
};

using detail::getWorldDelta;
using detail::rsqrtFast;

} // namespace

void TornadoMove::calc_() {
    const f32 add_rate = static_cast<f32>(*detail::ptrOf(mAmplitudeAddRate_s));
    const f32 max_amp = static_cast<f32>(*detail::ptrOf(mMaxAmplitude_s));
    const f32 dt = getWorldDelta();
    botw::abi::call<void>(0x02034490u, &mAmplitude, max_amp, add_rate * dt);

    const auto* actor = reinterpret_cast<const ActorMtxView*>(detail::ptrOf(mActor));
    const f32 cur_x = static_cast<f32>(actor->mMtx[0][3]);
    const f32 cur_y = static_cast<f32>(actor->mMtx[1][3]);
    const f32 cur_z = static_cast<f32>(actor->mMtx[2][3]);

    const f32 r00 = static_cast<f32>(mRotMtx[0][0]);
    const f32 r01 = static_cast<f32>(mRotMtx[0][1]);
    const f32 r02 = static_cast<f32>(mRotMtx[0][2]);
    const f32 r10 = static_cast<f32>(mRotMtx[1][0]);
    const f32 r11 = static_cast<f32>(mRotMtx[1][1]);
    const f32 r12 = static_cast<f32>(mRotMtx[1][2]);
    const f32 r20 = static_cast<f32>(mRotMtx[2][0]);
    const f32 r21 = static_cast<f32>(mRotMtx[2][1]);
    const f32 r22 = static_cast<f32>(mRotMtx[2][2]);

    const f32 speed_x = static_cast<f32>(mSpeedX);
    const f32 zero_scaled = 0.0f * speed_x;
    const f32 fwd_z = static_cast<f32>(*detail::ptrOf(mMaxSpeed_s)) * speed_x;
    const f32 fx = std::fmaf(r02, fwd_z, std::fmaf(r00, zero_scaled, r01 * zero_scaled));
    const f32 fy = std::fmaf(r12, fwd_z, std::fmaf(r10, zero_scaled, r11 * zero_scaled));
    const f32 fz = std::fmaf(r22, fwd_z, std::fmaf(r20, zero_scaled, r21 * zero_scaled));

    botw::GuestLocal<sead::Vector3f> fwd_vec{};
    fwd_vec->x = fx;
    fwd_vec->y = fy;
    fwd_vec->z = fz;
    botw::GuestLocal<sead::Vector3f> side_vec{};
    botw::abi::call<void>(0x03c6fc8cu, fwd_vec.ptr(), detail::globalPtr(0x10549de8u),
                          side_vec.ptr());

    f32 sx = static_cast<f32>(side_vec->x);
    f32 sy = static_cast<f32>(side_vec->y);
    f32 sz = static_cast<f32>(side_vec->z);
    const f32 side_len_sq = std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy));
    if (side_len_sq > 0.0f) {
        const f32 inv = rsqrtFast(side_len_sq);
        sx *= inv;
        sy *= inv;
        sz *= inv;
    }

    const f32 sin_arg = static_cast<f32>(mSpeedX) * static_cast<f32>(*detail::ptrOf(mFrequency_s));
    const f32 sway = botw::abi::call<f32>(0x04210514u, sin_arg) * static_cast<f32>(mAmplitude);
    sx *= sway;
    sy *= sway;
    sz *= sway;

    botw::abi::call<void>(0x037924b4u, &mSpeedX);

    const f32 goal_x = (static_cast<f32>(mOriginPos.x) + fx) + sx;
    const f32 goal_y = (static_cast<f32>(mOriginPos.y) + fy) + sy;
    const f32 goal_z = (static_cast<f32>(mOriginPos.z) + fz) + sz;
    f32 dx = goal_x - cur_x;
    f32 dy = goal_y - cur_y;
    f32 dz = goal_z - cur_z;
    f32 dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (dist > 0.0f) {
        const f32 inv = rsqrtFast(dist);
        dist = dist * inv;
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    const f32 max_step = std::fmaf(static_cast<f32>(mAmplitude), 0.05000000074505806f,
                                   static_cast<f32>(*detail::ptrOf(mMaxSpeed_s)));
    const f32 step = (max_step - dist >= 0.0f) ? dist : max_step;
    const f32 new_x = dx * step + cur_x;
    const f32 new_z = dz * step + cur_z;

    botw::GuestLocal<Matrix34Buf> out_mtx{};
    out_mtx->m[0] = mRotMtx[0][0];
    out_mtx->m[1] = mRotMtx[0][1];
    out_mtx->m[2] = mRotMtx[0][2];
    out_mtx->m[3] = new_x;
    out_mtx->m[4] = mRotMtx[1][0];
    out_mtx->m[5] = mRotMtx[1][1];
    out_mtx->m[6] = mRotMtx[1][2];
    out_mtx->m[7] = mOriginPos.y;
    out_mtx->m[8] = mRotMtx[2][0];
    out_mtx->m[9] = mRotMtx[2][1];
    out_mtx->m[10] = mRotMtx[2][2];
    out_mtx->m[11] = new_z;

    constexpr f32 kEps = 1.1920928955078125e-07f;
    if (void* body = detail::readPtr(detail::ptrOf(mActor), 0xf4); body != nullptr)
        botw::abi::call<void>(0x03489a80u, body, out_mtx.ptr(), kEps);

    if (void* sensor = detail::readPtr(this, 0x84); sensor != nullptr) {
        if (botw::abi::call<u32>(0x03485c18u, sensor) != 0u)
            botw::abi::call<void>(0x03486cd4u, detail::readPtr(this, 0x84), out_mtx.ptr(), 1u);
    }

    botw::abi::call<void>(0x037924b4u, &mHitTimerA);
    if (!(static_cast<f32>(mHitTimerA) > kEps) && detail::readPtr(this, 0x84) == nullptr) {
        void* cur_actor = detail::ptrOf(mActor);
        void* rb_name_obj = botw::abi::call<void*>(0x02c1961cu);
        detail::vcallAt<void>(rb_name_obj, 0x04, 0x1c);
        void* sensor =
            botw::abi::call<void*>(0x037a7f44u, cur_actor, detail::readPtr(rb_name_obj, 0),
                                   detail::globalPtr(0x100b3384u));
        detail::writePtr(this, 0x84, sensor);
        if (sensor != nullptr && botw::abi::call<u32>(0x03485c18u, sensor) == 0u) {
            botw::abi::call<void>(0x03486cd4u, detail::readPtr(this, 0x84), out_mtx.ptr(), 1u);
            botw::abi::call<void>(0x03485e4cu, detail::readPtr(this, 0x84));
            void* sensor2 = detail::readPtr(this, 0x84);
            detail::writeField<u32>(sensor2, 0x50,
                                    detail::readField<u32>(sensor2, 0x50) | 0x01000000u);
            botw::abi::call<void>(0x0348cfa4u, detail::readPtr(this, 0x84), 0.0f);
        }
    }

    if (botw::abi::call<u32>(0x0242d710u, this) != 0u)
        detail::setFinished(this);
}

bool TornadoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad00u, 0x1048acfcu, 0x100b3358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3338u>>(type);
}

bool TornadoMove::init_(sead::Heap* heap) { return true; }

void TornadoMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* actor = reinterpret_cast<const ActorMtxView*>(detail::ptrOf(mActor));
    const f32 k336c = detail::readGlobal<f32>(0x100b336cu);
    const f32 del_t = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mDeleteTimer_s)));
    const f32 k3368 = detail::readGlobal<f32>(0x100b3368u);
    mDeleteTimerB = del_t;
    mTimer64 = k336c;
    mDeleteTimerA = del_t;
    const f32 hit_t = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mIgnoreHitFrame_s)));
    mSpeedX = k3368;
    mHitTimerB = hit_t;
    mTimer52 = k336c;
    mHitTimerA = hit_t;
    mSpeedZ = detail::readGlobal<f32>(0x100b3370u);
    mSpeedY = k3368;
    mAmplitude = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mMinAmplitude_s)));

    be<f32> mtx[3][4];
    std::memcpy(mtx, actor->mMtx, sizeof(mtx));
    mOriginPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[1][3])));
    mOriginPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[0][3])));
    mOriginPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[2][3])));
    std::memcpy(&mRotMtx[0][0], &mtx[0][0], sizeof(be<f32>) * 2);
    std::memcpy(&mRotMtx[1][0], &mtx[1][0], sizeof(be<f32>) * 2);
    std::memcpy(&mRotMtx[2][0], &mtx[2][0], sizeof(be<f32>) * 2);
    mRotMtx[0][2] = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[0][2])));
    mRotMtx[1][2] = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[1][2])));
    mRotMtx[2][2] = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[2][2])));

    if (auto* body = detail::ptrOf(actor->mBody))
        botw::abi::call<void>(0x0348cfa4u, body, k3368);
}

void TornadoMove::loadParams_() {
    getStaticParam(&mMaxAmplitude_s, "MaxAmplitude");
    getStaticParam(&mMinAmplitude_s, "MinAmplitude");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mAmplitudeAddRate_s, "AmplitudeAddRate");
    getStaticParam(&mDeleteTimer_s, "DeleteTimer");
    getStaticParam(&mFrequency_s, "Frequency");
    getStaticParam(&mIgnoreHitFrame_s, "IgnoreHitFrame");
}

void TornadoMove::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x84);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x03485c18u, val_1);
    if (res_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(this, 0x84);
    botw::abi::call<void>(0x03485f68u, val_3);
    detail::writeField<u32>(this, 0x84, static_cast<u32>(0u));
}

BOTW_EXPORT(0x0242d790, &TornadoMove::calc_);
BOTW_EXPORT(0x0242dce4, &TornadoMove::leave_);
BOTW_EXPORT(0x0242df48, &TornadoMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242d55c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242d5b0, &TornadoMove::init_);
BOTW_EXPORT(0x0242d5b8, &TornadoMove::enter_);
BOTW_EXPORT(0x0242dd34, &TornadoMove::loadParams_);

} // namespace uking::action
