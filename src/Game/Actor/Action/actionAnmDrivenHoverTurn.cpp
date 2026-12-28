// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenHoverTurn.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

inline f32 invSqrtHoverTurn(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    return -std::fmaf(est_sq, x, -3.0f) * half_est;
}

} // namespace

bool AnmDrivenHoverTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487554u, 0x10487550u, 0x100196c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487540u, 0x10487544u, 0x100196b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100196a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019698u>>(type);
}

bool AnmDrivenHoverTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020cf5ecu, this, heap);
}
void AnmDrivenHoverTurn::leave_() { botw::abi::tail_call<void>(0x020cf9d4u, this); }

void AnmDrivenHoverTurn::loadParams_() {
    botw::abi::call<void>(0x020cfa10u, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AnmDrivenHoverTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020cf5f4u, this);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x40), detail::ptrOf(mActor));
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x26c);
    detail::writeField<f32>(this, 0x64, fval_1);
}

void AnmDrivenHoverTurn::calc_() {
    botw::abi::call<void>(0x020cf6c4u, this);

    void* actor = detail::ptrOf(mActor);
    const f32 px = detail::readField<f32>(actor, 0x204);
    const f32 py = detail::readField<f32>(actor, 0x214);
    const f32 pz = detail::readField<f32>(actor, 0x224);

    botw::GuestLocal<sead::Vector3f> gravity;
    botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);

    f32 ux = -static_cast<f32>(gravity->x);
    f32 uy = -static_cast<f32>(gravity->y);
    f32 uz = -static_cast<f32>(gravity->z);
    const f32 zero = detail::readGlobal<f32>(0x100196d8u);
    const f32 u_sq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    f32 u_len = u_sq;
    if (u_sq > zero) {
        const f32 inv = invSqrtHoverTurn(u_sq);
        ux *= inv;
        uy *= inv;
        uz *= inv;
        u_len = u_sq * inv;
    }
    if (u_len < detail::readGlobal<f32>(0x100196e4u)) {
        const auto& world_up = botw::global_at<sead::Vector3f, 0x10549de8u>();
        ux = static_cast<f32>(world_up.x);
        uy = static_cast<f32>(world_up.y);
        uz = static_cast<f32>(world_up.z);
    }
    botw::GuestLocal<sead::Vector3f> up;
    up->x = ux;
    up->y = uy;
    up->z = uz;

    const sead::Vector3f* target = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<sead::Vector3f> to_target;
    to_target->x = static_cast<f32>(target->x) - px;
    to_target->y = static_cast<f32>(target->y) - py;
    to_target->z = static_cast<f32>(target->z) - pz;
    botw::abi::call<void>(0x037cfcc4u, to_target.ptr(), to_target.ptr(), up.ptr());

    const f32 tx = static_cast<f32>(to_target->x);
    const f32 ty = static_cast<f32>(to_target->y);
    const f32 tz = static_cast<f32>(to_target->z);
    const f32 t_sq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
    if (t_sq > zero) {
        const f32 inv = invSqrtHoverTurn(t_sq);
        to_target->x = tx * inv;
        to_target->y = ty * inv;
        to_target->z = tz * inv;
    }

    const f32 rot_speed = static_cast<f32>(*detail::ptrOf(mRotSpeed_s));
    const f32 rot_acc = static_cast<f32>(*detail::ptrOf(mRotAccRatio_s));
    const u32 mgr = detail::readGlobal<u32>(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const u32 val_ptr = detail::readGlobal<u32>(mgr + 0xc0u + (slot < 3u ? slot * 4u : 0u));
    const f32 dt = detail::readGlobal<f32>(val_ptr);
    botw::abi::call<void>(0x02034490u, &mRotSpeedCur, rot_speed, (rot_speed * rot_acc) * dt);

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x40), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x40), to_target.ptr(), up.ptr(), 1u,
                          static_cast<f32>(*detail::ptrOf(mBaseRotRatio_s)),
                          static_cast<f32>(mRotSpeedCur), zero);
    botw::abi::call<void>(0x02b81574u, detail::fieldPtr(this, 0x40), detail::ptrOf(mActor));

    void* actor2 = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> front;
    front->x = detail::readField<f32>(actor2, 0x200);
    front->y = detail::readField<f32>(actor2, 0x210);
    front->z = detail::readField<f32>(actor2, 0x220);
    botw::abi::call<void>(0x037cfcc4u, front.ptr(), front.ptr(), up.ptr());

    f32 fx = static_cast<f32>(front->x);
    f32 fy = static_cast<f32>(front->y);
    f32 fz = static_cast<f32>(front->z);
    const f32 f_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (f_sq > zero) {
        const f32 inv = invSqrtHoverTurn(f_sq);
        fx *= inv;
        fy *= inv;
        fz *= inv;
    }

    const f32 dot = std::fmaf(
        static_cast<f32>(to_target->z), fz,
        std::fmaf(static_cast<f32>(to_target->x), fx, static_cast<f32>(to_target->y) * fy));
    const f32 cos_limit =
        botw::abi::call<f32>(0x0205495cu, static_cast<f32>(*detail::ptrOf(mFinRotate_s)));
    if (!(dot < cos_limit)) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x020d0080, &AnmDrivenHoverTurn::enter_);
BOTW_EXPORT(0x020d00c4, &AnmDrivenHoverTurn::calc_);
BOTW_EXPORT(0x020d0498, &AnmDrivenHoverTurn::loadParams_);
BOTW_EXPORT(0x020d007c, &AnmDrivenHoverTurn::init_);
BOTW_EXPORT(0x020d0494, &AnmDrivenHoverTurn::leave_);
BOTW_EXPORT(0x020d0028, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cf58cu>);
BOTW_EXPORT(0x020d094c, &AnmDrivenHoverTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
