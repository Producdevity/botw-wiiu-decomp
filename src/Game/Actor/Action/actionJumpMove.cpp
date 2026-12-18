// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpMove.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

using detail::invSqrt;

[[maybe_unused]] f32 randUnitF32() {
    void* rng = detail::readGlobalPtr(0x1046c948u);
    u32 raw = botw::abi::call<u32>(0x030c499cu, rng);
    return std::bit_cast<f32>((raw >> 9) | 0x3f800000u) - 1.0f;
}

} // namespace

bool JumpMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897f0u, 0x104897ecu, 0x1007419cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007418cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007417cu>>(type);
}

bool JumpMove::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void JumpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr)
        return;

    f32 wait = static_cast<f32>(*detail::ptrOf(mPreJumpWait_s));
    detail::writeField<f32>(this, 0x2c, wait);
    detail::writeField<f32>(this, 0x30, wait);
    detail::writeField<f32>(this, 0x34, -1.0f);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<f32>(this, 0x38, detail::readField<f32>(actor, 0x204));
    detail::writeField<f32>(this, 0x3c, detail::readField<f32>(actor, 0x214));
    detail::writeField<f32>(this, 0x40, detail::readField<f32>(actor, 0x224));

    f32 rand_angle = static_cast<f32>(*detail::ptrOf(mRandAngleLimit_s));
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = detail::readField<f32>(phys, 0x34);
    dir->y = detail::readField<f32>(phys, 0x38);
    dir->z = detail::readField<f32>(phys, 0x3c);

    for (s32 attempt = 0; attempt < 3; ++attempt) {
        if (attempt == 2) {
            dir->x = -static_cast<f32>(dir->x);
            dir->y = -static_cast<f32>(dir->y);
            dir->z = -static_cast<f32>(dir->z);
            botw::abi::call<void>(0x022be198u, this, detail::fieldPtr(this, 0x38), dir.ptr(), 5.0f,
                                  rand_angle + rand_angle);
            break;
        }
        botw::GuestLocal<sead::Vector3f> cand_pos;
        botw::abi::call<void>(0x022be198u, this, cand_pos.ptr(), dir.ptr(), 5.0f, rand_angle);

        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> start_pos;
        start_pos->x = detail::readField<f32>(cur_actor, 0x204);
        start_pos->y = detail::readField<f32>(cur_actor, 0x214);
        start_pos->z = detail::readField<f32>(cur_actor, 0x224);

        if (botw::abi::call<u32>(0x02b678a8u, start_pos.ptr(), cand_pos.ptr(), 0u, 0u, 0u, 0.5f) ==
            0u) {
            botw::GuestLocal<sead::Vector3f> ray_start;
            ray_start->x = static_cast<f32>(cand_pos->x) + 0.0f;
            ray_start->y = static_cast<f32>(cand_pos->y) + 5.0f;
            ray_start->z = static_cast<f32>(cand_pos->z);
            botw::GuestLocal<sead::Vector3f> ray_dir;
            ray_dir->x = -detail::readGlobal<f32>(0x10549de8u);
            ray_dir->y = -detail::readGlobal<f32>(0x10549decu);
            ray_dir->z = -detail::readGlobal<f32>(0x10549df0u);
            botw::abi::call<void>(0x02b67150u, detail::fieldPtr(this, 0x38), ray_start.ptr(),
                                  ray_dir.ptr(), 10.0f);
            break;
        }
    }

    f32 jump_h = static_cast<f32>(*detail::ptrOf(mJumpHeight_s));
    f32 span_h = jump_h * 1.5f - jump_h;
    f32 h = std::fmaf(randUnitF32(), span_h, jump_h);
    detail::writeField<u8>(this, 0x5e, 0u);
    detail::writeField<u32>(this, 0x58, 0u);
    detail::writeField<u8>(this, 0x5c, 0u);
    detail::writeField<u8>(this, 0x5d, 0u);
    detail::writeField<f32>(this, 0x54, h);

    void* a2 = detail::ptrOf(mActor);
    f32 dx = detail::readField<f32>(this, 0x38) - detail::readField<f32>(a2, 0x204);
    f32 dy = 0.0f;
    f32 dz = detail::readField<f32>(this, 0x40) - detail::readField<f32>(a2, 0x224);
    detail::writeField<f32>(this, 0x44, dx);
    detail::writeField<f32>(this, 0x48, dy);
    detail::writeField<f32>(this, 0x4c, dz);
    f32 dsq = std::fmaf(dx, dx, dz * dz);
    if (dsq > 0.0f) {
        f32 inv = invSqrt(dsq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        detail::writeField<f32>(this, 0x44, dx);
        detail::writeField<f32>(this, 0x48, dy);
        detail::writeField<f32>(this, 0x4c, dz);
    }

    if (dx == 0.0f && dz == 0.0f) {
        detail::writeField<f32>(this, 0x44, detail::readField<f32>(phys, 0x34));
        detail::writeField<f32>(this, 0x48, detail::readField<f32>(phys, 0x38));
        detail::writeField<f32>(this, 0x4c, detail::readField<f32>(phys, 0x3c));
        detail::writeField<f32>(this, 0x54, 0.0f);
        detail::setFailed(this);
        return;
    }

    f32 min_spd = static_cast<f32>(*detail::ptrOf(mMinMoveSpeed_s));
    f32 max_spd = static_cast<f32>(*detail::ptrOf(mMaxMoveSpeed_s));
    f32 spd = std::fmaf(randUnitF32(), max_spd - min_spd, min_spd) * 30.0f;
    detail::writeField<f32>(this, 0x50, spd);
    botw::abi::call<void>(0x03448b44u, phys, 0.0f);

    u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(mASKey_s.cstr()[0]) != null_ch) {
        mASKey_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mASKey_s.cstr(), 0u, 0u, 0u, -1.0f);
    }
}

void JumpMove::leave_() {}

void JumpMove::loadParams_() {
    getStaticParam(&mPreJumpWait_s, "PreJumpWait");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mMinMoveSpeed_s, "MinMoveSpeed");
    getStaticParam(&mRandAngleLimit_s, "RandAngleLimit");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASKey_s, "ASKey");
}

bool JumpMove::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x5e);
    return (val_1) != 0;
}

BOTW_EXPORT(0x022befa0, &JumpMove::isFinished);
BOTW_EXPORT(0x022beee4, &JumpMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022befa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022be190, &JumpMove::init_);
BOTW_EXPORT(0x022be390, &JumpMove::enter_);
BOTW_EXPORT(0x022bed04, &JumpMove::leave_);
BOTW_EXPORT(0x022bed08, &JumpMove::loadParams_);

} // namespace uking::action
