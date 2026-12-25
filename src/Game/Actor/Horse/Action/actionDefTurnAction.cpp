// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefTurnAction.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {
#if BOTW_GUEST_LAYOUT
struct Mtx33 {
    be<f32> m[3][3];
};
BOTW_CHECK_SIZE(Mtx33, 0x24);

constexpr f32 kFloatEpsilon = 1.1920928955078125e-07f;
constexpr f32 kJumpEps = 0.009999999776482582f;
constexpr f32 kFinishAngle = 0.01745329238474369f;

f32 dotPairedSingle(const sead::Vector3f& a, const sead::Vector3f& b) {
    const f32 px = static_cast<f32>(static_cast<f64>(static_cast<f32>(a.x)) *
                                    static_cast<f64>(static_cast<f32>(b.x)));
    const f32 py = static_cast<f32>(static_cast<f64>(static_cast<f32>(a.y)) *
                                    static_cast<f64>(static_cast<f32>(b.y)));
    const f32 xy = static_cast<f32>(static_cast<f64>(px) + static_cast<f64>(py));
    return static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(a.z)),
                                     static_cast<f64>(static_cast<f32>(b.z)),
                                     static_cast<f64>(xy)));
}
#endif
} // namespace

void DefTurnAction::loadParams_() {
    getStaticParam(&mWaitRotate_s, "WaitRotate");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool DefTurnAction::init_(sead::Heap* heap) { return true; }

void DefTurnAction::calc_() {
#if BOTW_GUEST_LAYOUT
    using namespace uking::action::detail;
    void* rb = botw::abi::call<void*>(0x037966a8u, ptrOf(mActor));
    if (!rb) {
        detail::setFailed(this);
        return;
    }

    mCurDir.x = readField<f32>(rb, 0x34);
    mCurDir.y = 0.0f;
    mCurDir.z = readField<f32>(rb, 0x3c);

    void* actor = ptrOf(mActor);
    f32 tx = static_cast<f32>(mTargetPos_d->x) - readField<f32>(actor, 0x204);
    f32 ty = 0.0f;
    f32 tz = static_cast<f32>(mTargetPos_d->z) - readField<f32>(actor, 0x224);
    const f32 tlen_sq = std::fmaf(tx, tx, tz * tz);
    if (tlen_sq > 0.0f) {
        const f32 inv = invSqrt(tlen_sq);
        tx *= inv;
        ty *= inv;
        tz *= inv;
    }
    if ((tx == 0.0f && ty == 0.0f && tz == 0.0f) || !(tx == tx && ty == ty && tz == tz)) {
        tx = static_cast<f32>(mCurDir.x);
        ty = static_cast<f32>(mCurDir.y);
        tz = static_cast<f32>(mCurDir.z);
    }

    botw::GuestLocal<sead::Vector3f> target_dir;
    target_dir->x = tx;
    target_dir->y = ty;
    target_dir->z = tz;

    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (static_cast<f32>(mTimer.x) <= kFloatEpsilon) {
        f32 cx = static_cast<f32>(mCurDir.x);
        f32 cz = static_cast<f32>(mCurDir.z);
        const f32 clen_sq = std::fmaf(cx, cx, cz * cz);
        if (clen_sq > 0.0f) {
            const f32 inv = rsqrtFast(clen_sq);
            cx *= inv;
            cz *= inv;
        }
        f32 dx = static_cast<f32>(target_dir->x);
        f32 dz = static_cast<f32>(target_dir->z);
        const f32 dlen_sq = std::fmaf(dx, dx, dz * dz);
        if (dlen_sq > 0.0f) {
            const f32 inv = rsqrtFast(dlen_sq);
            dx *= inv;
            dz *= inv;
        }
        const f32 cross_y = std::fmaf(dx, cz, -(dz * cx));
        const f32 sign = (cross_y >= 0.0f) ? 1.0f : -1.0f;

        const f32 dot = dotPairedSingle(mCurDir, *target_dir);
        botw::GuestLocal<sead::Vector3f> cross_vec;
        botw::abi::call<void>(0x03c6fc8cu, &mCurDir, target_dir.ptr(), cross_vec.ptr());
        const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_vec.ptr());
        const f32 angle = botw::abi::call<f32>(0x04210e90u, cross_len, dot);

        const f32 rot_speed = static_cast<f32>(*mRotateSpeed_s);
        if (angle > rot_speed) {
            botw::GuestLocal<sead::Vector3f> rot_vec;
            rot_vec->x = 0.0f;
            rot_vec->y = rot_speed * sign;
            rot_vec->z = 0.0f;
            botw::GuestLocal<Mtx33> rot_mtx;
            botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), rot_vec.ptr());

            const f32 ox = static_cast<f32>(mCurDir.x);
            const f32 oy = static_cast<f32>(mCurDir.y);
            const f32 oz = static_cast<f32>(mCurDir.z);
            const f32 nx = std::fmaf(static_cast<f32>(rot_mtx->m[0][2]), oz,
                                     std::fmaf(static_cast<f32>(rot_mtx->m[0][0]), ox,
                                               static_cast<f32>(rot_mtx->m[0][1]) * oy));
            const f32 ny = std::fmaf(static_cast<f32>(rot_mtx->m[1][2]), oz,
                                     std::fmaf(static_cast<f32>(rot_mtx->m[1][0]), ox,
                                               static_cast<f32>(rot_mtx->m[1][1]) * oy));
            const f32 nz = std::fmaf(static_cast<f32>(rot_mtx->m[2][2]), oz,
                                     std::fmaf(static_cast<f32>(rot_mtx->m[2][0]), ox,
                                               static_cast<f32>(rot_mtx->m[2][1]) * oy));
            mCurDir.x = nx;
            mCurDir.y = ny;
            mCurDir.z = nz;
        } else {
            const f32 nx = static_cast<f32>(target_dir->x);
            const f32 ny = static_cast<f32>(target_dir->y);
            const f32 nz = static_cast<f32>(target_dir->z);
            mCurDir.x = nx;
            mCurDir.y = ny;
            mCurDir.z = nz;
            const f32 nlen_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
            if (nlen_sq > 0.0f) {
                const f32 inv = rsqrtFast(nlen_sq);
                mCurDir.x = nx * inv;
                mCurDir.y = ny * inv;
                mCurDir.z = nz * inv;
            }
        }
    } else if (botw::abi::call<s32>(0x0379253cu, &mTimer, static_cast<f32>(mWaitTime)) != 0) {
        const f32 jh = static_cast<f32>(*mJumpHeight_s);
        if (jh < -kJumpEps || jh > kJumpEps) {
            if (botw::abi::call<s32>(0x0344a570u, rb) != 0 &&
                (readField<u32>(rb, 0xe8) & 1u) == 0u) {
                botw::abi::call<void>(0x0344e840u, rb, static_cast<f32>(*mJumpHeight_s));
                botw::abi::call<void>(0x0344a3e8u, rb, 1);
            }
        }
    }

    botw::abi::call<void>(0x0344a29cu, rb, &mCurDir);
    botw::abi::call<void>(0x03448b44u, rb, 0.0f);
    botw::abi::call<void>(0x0344b2bcu, rb, fieldPtr(rb, 0x34));
    void* sub = vcallAt<void*>(ptrOf(mActor), 0xe8, 0x16c);
    if (sub != nullptr)
        botw::abi::call<void>(0x03467cfcu, sub, &mCurDir);

    if (botw::abi::call<s32>(0x0379253cu, &mTimer, static_cast<f32>(mWaitTime)) == 0) {
        const f32 dot2 = dotPairedSingle(mCurDir, *target_dir);
        botw::GuestLocal<sead::Vector3f> cross_vec2;
        botw::abi::call<void>(0x03c6fc8cu, &mCurDir, target_dir.ptr(), cross_vec2.ptr());
        const f32 cross_len2 = botw::abi::call<f32>(0x03c6fcf0u, cross_vec2.ptr());
        const f32 angle2 = botw::abi::call<f32>(0x04210e90u, cross_len2, dot2);
        if (!(angle2 > kFinishAngle))
            detail::setFinished(this);
    }
#endif
}

void DefTurnAction::leave_() {}

bool DefTurnAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcf4u, 0x10492cd0u, 0x102a71f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a71e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a71d0u>>(type);
}

BOTW_EXPORT(0x032c0f94, &DefTurnAction::loadParams_);

BOTW_EXPORT(0x032c0934, &DefTurnAction::init_);
BOTW_EXPORT(0x032c09e0, &DefTurnAction::calc_);
BOTW_EXPORT(0x032c0f90, &DefTurnAction::leave_);
BOTW_EXPORT(0x032c1440, &DefTurnAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c14fc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
