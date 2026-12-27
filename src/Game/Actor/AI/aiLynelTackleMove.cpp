// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelTackleMove.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isTackleChild(const LynelTackleMove* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

f32 rsqrtTackle(f32 x, f32 half, f32 three) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return -std::fmaf(est * est, x, -three) * (est * half);
}

} // namespace

bool LynelTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb7cu, 0x1048cb78u, 0x10124514u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101244f4u>>(type);
}

bool LynelTackleMove::init_(sead::Heap* heap) { return true; }

void LynelTackleMove::calc_() {
    const f32 zero = detail::readGlobal<f32>(0x1012456cu);
    if (detail::readField<f32>(this, 0x30) > zero)
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x30));

    auto* const child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFailed(child)) {
            setFailed();
            return;
        }
        if (!isTackleChild(this, 0x10124574u)) {
            setFinished();
            return;
        }
        botw::abi::call<void>(0x02753460u, this);
        return;
    }

    if (aiIsChildChangeable(child)) {
        if (isTackleChild(this, 0x10124574u) && botw::abi::call<s32>(0x02753638u, this) != 0) {
            botw::abi::call<void>(0x02753460u, this);
            return;
        }

        if (!(detail::readField<f32>(this, 0x30) > zero)) {
            void* const actor = rawPtr(mActor);
            botw::GuestLocal<sead::Vector3f> front;
            front->x = detail::readField<f32>(actor, 0x200);
            front->y = detail::readField<f32>(actor, 0x210);
            front->z = detail::readField<f32>(actor, 0x220);

            botw::GuestLocal<sead::Vector3f> gravity;
            botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);

            f32 ux = -static_cast<f32>(gravity->x);
            f32 uy = -static_cast<f32>(gravity->y);
            f32 uz = -static_cast<f32>(gravity->z);
            const f32 three = detail::readGlobal<f32>(0x1012454cu);
            const f32 eps = detail::readGlobal<f32>(0x10124524u);
            const f32 half = detail::readGlobal<f32>(0x10124548u);

            const f32 up_sq_len = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
            f32 up_len = up_sq_len;
            if (up_sq_len > eps) {
                const f32 inv = rsqrtTackle(up_sq_len, half, three);
                ux *= inv;
                uy *= inv;
                uz *= inv;
                up_len = up_sq_len * inv;
            }

            botw::GuestLocal<sead::Vector3f> up;
            if (up_len < zero) {
                *up = botw::global_at<sead::Vector3f, 0x10549de8u>();
            } else {
                up->x = ux;
                up->y = uy;
                up->z = uz;
            }

            botw::abi::call<void>(0x037cfcc4u, front.ptr(), front.ptr(), up.ptr());

            const f32 fx = static_cast<f32>(front->x);
            const f32 fy = static_cast<f32>(front->y);
            const f32 fz = static_cast<f32>(front->z);
            const f32 front_sq_len = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
            if (front_sq_len > eps) {
                const f32 inv = rsqrtTackle(front_sq_len, half, three);
                front->x = fx * inv;
                front->y = fy * inv;
                front->z = fz * inv;
            }

            void* const vel_actor = rawPtr(mActor);
            const f32 vx = detail::readField<f32>(vel_actor, 0x25c);
            const f32 vy = detail::readField<f32>(vel_actor, 0x260);
            const f32 vz = detail::readField<f32>(vel_actor, 0x264);
            const f32 dot_xy =
                (vx * static_cast<f32>(front->x)) + (vy * static_cast<f32>(front->y));
            const f32 dot = std::fmaf(vz, static_cast<f32>(front->z), dot_xy);
            const f32 dist_arg = dot + detail::readGlobal<f32>(0x10124570u);

            if (botw::abi::call<u32>(0x02b6882cu, vel_actor, front.ptr(), 0u, 1u, 0u, dist_arg) !=
                0u) {
                setFailed();
                return;
            }
        }
    }

    if (isTackleChild(this, 0x10124574u)) {
        auto* const cur_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10124580u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x027542c4u});
        cur_child->setDynamicParamImpl<0x027545f4u>(detail::ptrOf(mTargetPos_d), key.ptr(),
                                                    pmf.ptr());
    }
}

void LynelTackleMove::leave_() { botw::abi::tail_call<void>(0x02753db4u, this); }

void LynelTackleMove::loadParams_() {
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mCloseEndAngle_s, "CloseEndAngle");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelTackleMove::isChangeable() const { return false; }

BOTW_EXPORT(0x02754788, &LynelTackleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02753238, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275328c, &LynelTackleMove::init_);
BOTW_EXPORT(0x027537fc, &LynelTackleMove::calc_);
BOTW_EXPORT(0x02753eb8, &LynelTackleMove::leave_);
BOTW_EXPORT(0x02753ebc, &LynelTackleMove::loadParams_);

BOTW_EXPORT(0x02754844, &LynelTackleMove::isChangeable);

} // namespace uking::ai
