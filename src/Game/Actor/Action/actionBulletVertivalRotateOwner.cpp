// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBulletVertivalRotateOwner.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionVector.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void BulletVertivalRotateOwner::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotSpdAccRatio_s, "RotSpdAccRatio");
    getStaticParam(&mOffsetY_s, "OffsetY");
}

bool BulletVertivalRotateOwner::init_(sead::Heap* heap) { return true; }

void BulletVertivalRotateOwner::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = actor::dynamicCast<actor::ActorView,
                                     actor::RuntimeType{0x104864c8u, 0x104864ccu, 0x100287a0u}>(
        detail::ptrOf(mActor));
    if (actor == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> diff{actor->getPosition()};
    actor::ActorAccess owner;
    owner.acquire<actor::RuntimeType{0x10485cd8u, 0x10485cdcu, 0x10028780u}>(
        *detail::fieldPtr<const actor::ProcLink>(actor, 0x7d8));

    const auto* owner_mtx = botw::abi::call<const actor::Mtx34*>(0x030e3a9cu, owner.ptr());
    const f32 owner_x = (*owner_mtx)[0][3];
    const f32 owner_y =
        static_cast<f32>((*owner_mtx)[1][3]) + static_cast<f32>(*detail::ptrOf(mOffsetY_s));
    const f32 owner_z = (*owner_mtx)[2][3];
    diff->x = static_cast<f32>(diff->x) - owner_x;
    diff->y = static_cast<f32>(diff->y) - owner_y;
    diff->z = static_cast<f32>(diff->z) - owner_z;

    const f32 len = detail::normalize(*diff);
    mDistSmooth.mValue = 0.0f;
    mDirSign = 1;
    mRadius = len;
    mDistSmooth.mPrev = 0.0f;
    mRotSpeedSmooth.mValue = 0.0f;
    mRotSpeedSmooth.mPrev = 0.0f;

    const auto* owner_mtx2 = botw::abi::call<const actor::Mtx34*>(0x030e3a9cu, owner.ptr());
    const f32 rx = (*owner_mtx2)[0][0];
    const f32 ry = (*owner_mtx2)[1][0];
    const f32 rz = (*owner_mtx2)[2][0];
    const f32 dx = diff->x;
    const f32 dy = diff->y;
    const f32 dz = diff->z;
    const f32 rx_dx = rx * dx;
    const f32 ry_dy = ry * dy;
    const f32 dot_right = std::fmaf(rz, dz, rx_dx + ry_dy);

    const auto ey = sead::Vector3f::ey();
    const f32 up_x = dx * static_cast<f32>(ey.x);
    const f32 up_y = dy * static_cast<f32>(ey.y);
    const f32 dot_up = std::fmaf(dz, static_cast<f32>(ey.z), up_x + up_y);
    botw::GuestLocal<sead::Vector3f> cross_vec{};
    botw::abi::call<void>(0x03c6fc8cu, diff.ptr(), detail::globalPtr(0x10549de8u), cross_vec.ptr());
    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_vec.ptr());
    const f32 angle = botw::abi::call<f32>(0x02022574u, cross_len, dot_up);
    mAngle = !(dot_right < 0.0f) ? -angle : angle;
    mFlags.set(Flag_Changeable);
}

void BulletVertivalRotateOwner::calc_() {
    auto* actor = actor::dynamicCast<actor::ActorView,
                                     actor::RuntimeType{0x104864c8u, 0x104864ccu, 0x100287a0u}>(
        detail::ptrOf(mActor));
    if (actor == nullptr) {
        detail::setFailed(this);
        return;
    }

    const f32 rate_scale = detail::readGlobal<f32>(0x100287b4u);
    botw::abi::call<void>(0x037942c0u, &mRotSpeedSmooth,
                          static_cast<f32>(*detail::ptrOf(mRotSpdAccRatio_s)),
                          static_cast<f32>(*detail::ptrOf(mRotSpeed_s)) * rate_scale);
    botw::abi::call<void>(0x03793fccu, &mRotSpeedSmooth);

    actor::ActorAccess owner;
    owner.acquire<actor::RuntimeType{0x10485cd8u, 0x10485cdcu, 0x10028780u}>(
        *detail::fieldPtr<const actor::ProcLink>(actor, 0x7d8));

    const auto* owner_mtx = botw::abi::call<const actor::Mtx34*>(0x030e3a9cu, owner.ptr());
    const f32 owner_x = (*owner_mtx)[0][3];
    const f32 owner_y =
        static_cast<f32>((*owner_mtx)[1][3]) + static_cast<f32>(*detail::ptrOf(mOffsetY_s));
    const f32 owner_z = (*owner_mtx)[2][3];

    const f32 next_ang =
        std::fmaf(static_cast<f32>(mDirSign), static_cast<f32>(mRotSpeedSmooth.mDelta),
                  static_cast<f32>(mAngle));
    mAngle = next_ang;
    const f32 wrapped_ang = botw::abi::call<f32>(0x037cd910u, next_ang);
    mAngle = wrapped_ang;

    const auto* owner_mtx2 = botw::abi::call<const actor::Mtx34*>(0x030e3a9cu, owner.ptr());
    botw::GuestLocal<sead::Vector3f> owner_front{};
    owner_front->x = (*owner_mtx2)[0][2];
    owner_front->y = (*owner_mtx2)[1][2];
    owner_front->z = (*owner_mtx2)[2][2];

    botw::GuestLocal<actor::Mtx34> rot_mtx{};
    botw::abi::call<void>(0x02017804u, rot_mtx.ptr(), owner_front.ptr(), wrapped_ang);
    botw::GuestLocal<sead::Vector3f> dir{sead::Vector3f::ey()};
    botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), dir.ptr(), dir.ptr());

    const f32 radius = mRadius;
    const f32 scaled_x = static_cast<f32>(dir->x) * radius;
    const f32 scaled_y = static_cast<f32>(dir->y) * radius;
    const f32 target_x = scaled_x + owner_x;
    const f32 target_y = scaled_y + owner_y;
    const f32 target_z = std::fmaf(static_cast<f32>(dir->z), radius, owner_z);

    const f32 cur_x = actor->mMtx[0][3];
    const f32 cur_y = actor->mMtx[1][3];
    const f32 cur_z = actor->mMtx[2][3];
    botw::GuestLocal<sead::Vector3f> delta{};
    delta->x = target_x - cur_x;
    delta->y = target_y - cur_y;
    delta->z = target_z - cur_z;

    const f32 dist = detail::normalize(*delta);
    botw::GuestLocal<be<f32>> target_dist{dist};
    botw::abi::call<void>(0x037941f0u, &mDistSmooth, target_dist.ptr(), rate_scale);
    botw::abi::call<void>(0x03793fccu, &mDistSmooth);

    const f32 step = mDistSmooth.mDelta;
    const f32 step_x = static_cast<f32>(delta->x) * step;
    const f32 step_y = static_cast<f32>(delta->y) * step;
    botw::GuestLocal<sead::Vector3f> new_pos{};
    new_pos->x = step_x + cur_x;
    new_pos->y = step_y + cur_y;
    new_pos->z = std::fmaf(static_cast<f32>(delta->z), step, cur_z);
    botw::abi::call<void>(0x0339ded4u, actor, new_pos.ptr());
}

void BulletVertivalRotateOwner::leave_() {}

bool BulletVertivalRotateOwner::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487af4u, 0x10487af0u, 0x10028770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028750u>>(type);
}

BOTW_EXPORT(0x0212fd88, &BulletVertivalRotateOwner::loadParams_);

BOTW_EXPORT(0x0212f544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212f598, &BulletVertivalRotateOwner::init_);
BOTW_EXPORT(0x0212f5a0, &BulletVertivalRotateOwner::enter_);
BOTW_EXPORT(0x0212f934, &BulletVertivalRotateOwner::calc_);
BOTW_EXPORT(0x0212fd84, &BulletVertivalRotateOwner::leave_);
BOTW_EXPORT(0x0212ff30, &BulletVertivalRotateOwner::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
