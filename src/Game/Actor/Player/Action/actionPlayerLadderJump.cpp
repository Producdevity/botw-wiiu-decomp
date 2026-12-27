// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderJump.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

bool isModelASNameEqual(void* model, u32 expected_addr) {
    botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(expected_addr));
    auto* cur = botw::abi::call<sead::SafeString*>(0x0370e458u, model, 0u, 0u);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    const char* lhs = cur->cstr();
    detail::vcallAt<void>(expected.ptr(), 0x04, 0x1c);
    const char* rhs = expected->cstr();
    if (lhs == rhs)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 a = static_cast<u8>(lhs[i]);
        const u8 b = static_cast<u8>(rhs[i]);
        if (a != b)
            return false;
        if (a == nul)
            return true;
    }
    return false;
}

} // namespace

bool PlayerLadderJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff80u, 0x10491020u, 0x101d24ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d24dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d24ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d24bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d24acu>>(type);
}

void PlayerLadderJump::loadParams_() { getStaticParam(&mEnergyJump_s, "EnergyJump"); }

void PlayerLadderJump::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00200000u);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00000010u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00000200u);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00000080u);

    actor = detail::ptrOf(mActor);
    const f32 scale = detail::readGlobal<f32>(0x101e5fa0u);
    const f32 ratio =
        (detail::readField<f32>(actor, 0x12cc) - detail::readField<f32>(actor, 0x12d8)) / scale;
    const f32 threshold = detail::readGlobal<f32>(0x101d2500u);
    const f32 zero = detail::readGlobal<f32>(0x101d24fcu);
    detail::writeField<f32>(actor, 0x12b8, zero);

    actor = detail::ptrOf(mActor);
    if (ratio > threshold) {
        if (ratio > detail::readGlobal<f32>(0x101d2504u)) {
            detail::writeField<f32>(actor, 0x12b8, ratio - detail::readGlobal<f32>(0x101d2508u));
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x12b8) > zero)
                detail::writeField<f32>(actor, 0x12b8, zero);
        } else {
            detail::writeField<f32>(actor, 0x12b8, ratio);
        }
    }

    actor = detail::ptrOf(mActor);
    const bool use_alt = (detail::readField<f32>(actor, 0x12b8) > zero) ||
                         !isModelASNameEqual(detail::readPtr(actor, 0x394), 0x101d2518u);
    const f32 step_scale = detail::readGlobal<f32>(use_alt ? 0x101d2510u : 0x101d250cu);

    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x12cc,
                            std::fmaf(scale, step_scale, detail::readField<f32>(actor, 0x12cc)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                          botw::global_ptr_at<u8, 0x101d2524u>(), 1u,
                          detail::readGlobal<f32>(0x101d2514u));
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xb9c,
                          static_cast<f32>(*detail::ptrOf(mEnergyJump_s)));
}

void PlayerLadderJump::calc_() {
    const be<f32> zero_val = botw::global_at<be<f32>, 0x101d24fcu>();
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = zero_val;
    vel->y = zero_val;
    vel->z = zero_val;

    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(actor, 0x394), 0u, 0u) != 0u) {
        setFinished();
    } else {
        actor = detail::ptrOf(mActor);
        f32 fx = detail::readField<f32>(actor, 0x1570);
        const f32 fy = detail::readField<f32>(actor, 0x1580);
        f32 fz = detail::readField<f32>(actor, 0x1590);
        const f32 sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (sq > static_cast<f32>(zero_val)) {
            const f32 inv = detail::invSqrt(sq);
            fx *= inv;
            fz *= inv;
        }
        const f32 angle = botw::abi::call<f32>(0x04210e90u, fx, fz);
        const auto* raw_vel = botw::abi::call<const sead::Vector3f*>(
            0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
        vel->x = raw_vel->x;
        vel->y = raw_vel->y;
        vel->z = raw_vel->z;
        botw::abi::call<void>(0x037ce568u, vel.ptr(), angle);
        const f32 speed = detail::readField<f32>(detail::ptrOf(mActor), 0x12b8) /
                              detail::readGlobal<f32>(0x101d2510u) +
                          detail::readGlobal<f32>(0x101d2508u);
        vel->x = static_cast<f32>(vel->x) * speed;
        vel->y = static_cast<f32>(vel->y) * speed;
        vel->z = static_cast<f32>(vel->z) * speed;
    }

    const f32 dt = detail::getWorldDelta();
    auto* pos = detail::fieldPtr<sead::Vector3f>(detail::ptrOf(mActor), 0x12d4);
    pos->x = static_cast<f32>(pos->x) + static_cast<f32>(vel->x) * dt;
    pos->y = static_cast<f32>(pos->y) + static_cast<f32>(vel->y) * dt;
    pos->z = static_cast<f32>(pos->z) + static_cast<f32>(vel->z) * dt;
    botw::abi::call<void>(0x02da1fc4u, detail::ptrOf(mActor), pos);
}

void PlayerLadderJump::leave_() {
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x12d0);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x12c8);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x12cc);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d4, fval_2);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d8, fval_3);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12dc, fval_1);
}

BOTW_EXPORT(0x02ca4340, &PlayerLadderJump::enter_);
BOTW_EXPORT(0x02ca4640, &PlayerLadderJump::calc_);
BOTW_EXPORT(0x02ca487c, &PlayerLadderJump::leave_);
BOTW_EXPORT(0x02ca489c, &PlayerLadderJump::loadParams_);
BOTW_EXPORT(0x02ca4ba0, &PlayerLadderJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca4ce0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca42d4, &constructActionWithPad<PlayerLadderJump, 0x101d2548u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
