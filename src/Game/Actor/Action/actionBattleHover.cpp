// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleHover.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

bool BattleHover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487938u, 0x10487934u, 0x10023d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487930u, 0x1048792cu, 0x10023d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x10023d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x10023d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023ce0u>>(type);
}

bool BattleHover::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229fcdcu, this, heap);
}
void BattleHover::leave_() { botw::abi::tail_call<void>(0x0229fe7cu, this); }

void BattleHover::loadParams_() {
    botw::abi::call<void>(0x0229fe80u, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void BattleHover::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0229fce0u, this);
    botw::abi::call<void>(0x02b7f998u, mTurnCtrl, detail::ptrOf(mActor));
}

void BattleHover::calc_() {
    botw::abi::call<void>(0x0229fe08u, this);

    void* actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 ay = detail::readField<f32>(actor, 0x214);
    const f32 az = detail::readField<f32>(actor, 0x224);

    const sead::Vector3f* target = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = static_cast<f32>(target->x) - ax;
    dir->y = static_cast<f32>(target->y) - ay;
    dir->z = static_cast<f32>(target->z) - az;

    const f32 dx = static_cast<f32>(dir->x);
    const f32 dy = static_cast<f32>(dir->y);
    const f32 dz = static_cast<f32>(dir->z);
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        dir->x = dx * inv;
        dir->y = dy * inv;
        dir->z = dz * inv;
    }

    botw::abi::call<void>(0x02b7f8a0u, mTurnCtrl, actor);
    const f32 rot_speed = static_cast<f32>(*detail::ptrOf(mRotSpeed_s));
    botw::abi::call<void>(0x02b80f50u, mTurnCtrl, dir.ptr(), detail::globalPtr(0x10549de8u), 1u,
                          rot_speed);
    botw::abi::call<void>(0x02b81574u, mTurnCtrl, actor);
}

BOTW_EXPORT(0x0210e944, &BattleHover::enter_);
BOTW_EXPORT(0x0210e97c, &BattleHover::calc_);
BOTW_EXPORT(0x0210eaa4, &BattleHover::loadParams_);
BOTW_EXPORT(0x0210e940, &BattleHover::init_);
BOTW_EXPORT(0x0210eaa0, &BattleHover::leave_);
BOTW_EXPORT(0x0210eee4, &BattleHover::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
