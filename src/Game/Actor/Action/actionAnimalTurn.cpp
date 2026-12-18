// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalTurn.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr f32 kRadToDeg = 57.2957763671875f;

struct Matrix34f {
    be<f32> m[3][4];
};

void computeTurnAngleAndSign(void* ctrl, const sead::Vector3f* target_pos, f32& out_angle,
                             f32& out_sign) {
    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x0344c0b8u, ctrl, &*pos);

    void* front = detail::fieldPtr(ctrl, 0x34);
    f32 dx = detail::readField<f32>(target_pos, 0x0) - static_cast<f32>(pos->x);
    f32 dy = 0.0f;
    f32 dz = detail::readField<f32>(target_pos, 0x8) - static_cast<f32>(pos->z);
    const f32 len_sq = std::fmaf(dx, dx, dz * dz);
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    if (std::isnan(dx) || std::isnan(dy) || std::isnan(dz) ||
        (dx == 0.0f && dy == 0.0f && dz == 0.0f)) {
        dx = detail::readField<f32>(front, 0x0);
        dy = detail::readField<f32>(front, 0x4);
        dz = detail::readField<f32>(front, 0x8);
    }

    const f32 fx = detail::readField<f32>(front, 0x0);
    const f32 fy = detail::readField<f32>(front, 0x4);
    const f32 fz = detail::readField<f32>(front, 0x8);
    f32 dot = std::fmaf(fz, dz, fx * dx + fy * dy);
    if (dot < -1.0f)
        dot = -1.0f;
    else if (dot > 1.0f)
        dot = 1.0f;

    out_angle = botw::abi::call<f32>(0x0200113cu, dot);
    const f32 cross_y = std::fmaf(fx, dz, -(fz * dx));
    out_sign = cross_y >= 0.0f ? 1.0f : -1.0f;
}

} // namespace

void AnimalTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    void* unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (as_list == nullptr || ctrl == nullptr || unit == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<Matrix34f> mtx;
    botw::abi::call<void>(0x0344e6bcu, ctrl, &*mtx);
    botw::GuestLocal<sead::Vector3f> forward;
    forward->x = mtx->m[0][2];
    forward->y = mtx->m[1][2];
    forward->z = mtx->m[2][2];
    botw::abi::call<void>(0x0344a29cu, ctrl, &*forward);

    f32 angle = 0.0f;
    f32 sign = 0.0f;
    computeTurnAngleAndSign(ctrl, detail::ptrOf(mTargetPos_d), angle, sign);

    const volatile f32 max_rot_v = detail::readField<f32>(detail::ptrOf(mRotateAngleMax_s), 0x0);
    const f32 max_rot = max_rot_v;
    const f32 finish_range = detail::readField<f32>(detail::ptrOf(mFinishAngleRange_s), 0x0);
    if (angle < 0.0f)
        angle = 0.0f;
    else if (angle > max_rot)
        angle = max_rot;

    if (angle > finish_range) {
        const f32 signed_rad = angle * sign;
        botw::abi::call<void>(0x03713060u, as_list, 1u, 0u, 0.0f);
        botw::abi::call<void>(0x03713060u, as_list, 2u, 0u, 0.0f);
        botw::abi::call<void>(0x03713060u, as_list, 9u, 0u, -(signed_rad * kRadToDeg));
        botw::abi::call<void>(0x023572e8u, this, params);
    } else {
        botw::abi::call<void>(0x021e7e80u, this);
        detail::setFinished(this);
    }
}

void AnimalTurn::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimalTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874ecu, 0x104874e8u, 0x100185d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x100185c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x100185b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100185a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018594u>>(type);
}

bool AnimalTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}
void AnimalTurn::leave_() { botw::abi::tail_call<void>(0x02357394u, this); }

BOTW_EXPORT(0x020c9284, &AnimalTurn::init_);
BOTW_EXPORT(0x020c9288, &AnimalTurn::enter_);
BOTW_EXPORT(0x020c9ba0, &AnimalTurn::leave_);
BOTW_EXPORT(0x020c9ba4, &AnimalTurn::loadParams_);

BOTW_EXPORT(0x020c9230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x020ca024, &AnimalTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
