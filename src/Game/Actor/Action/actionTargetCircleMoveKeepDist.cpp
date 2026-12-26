// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleMoveKeepDist.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

#include <cmath>

namespace uking::action {

bool TargetCircleMoveKeepDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abb0u, 0x1048abacu, 0x100b012cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x100b011cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b010cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b00fcu>>(type);
}

bool TargetCircleMoveKeepDist::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0241e5b8u, this, heap);
}

void TargetCircleMoveKeepDist::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* target_pos = detail::readPtr(this, 0x20);
    void* actor = detail::ptrOf(mActor);
    const f32 dz = detail::readField<f32>(target_pos, 0x08) - detail::readField<f32>(actor, 0x224);
    const f32 dx = detail::readField<f32>(target_pos, 0x00) - detail::readField<f32>(actor, 0x204);
    const f32 dist_sq = std::fma(dx, dx, dz * dz);
    f32 scale = detail::readGlobal<f32>(0x100b013cu);
    if (dist_sq > scale)
        scale = detail::rsqrtFast(dist_sq);
    f32 dist = scale * dist_sq;
    const f32 min_dist = detail::readField<f32>(detail::readPtr(this, 0x18), 0);
    const f32 clamped_dist = ((dist - min_dist) >= 0.0f) ? dist : min_dist;
    detail::writeField<f32>(this, 0x64, clamped_dist);
    botw::abi::call<void>(0x0241e5c0u, this);
    detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_s.mStringTop), 1, 0, 0,
                          detail::readGlobal<f32>(0x100b0148u));
}

void TargetCircleMoveKeepDist::calc_() { botw::abi::tail_call<void>(0x0241e7d0u, this); }
void TargetCircleMoveKeepDist::leave_() { botw::abi::tail_call<void>(0x0241ef84u, this); }

void TargetCircleMoveKeepDist::loadParams_() {
    botw::abi::call<void>(0x0241ef88u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0241f9f4, &TargetCircleMoveKeepDist::loadParams_);
BOTW_EXPORT(0x0241f910, &TargetCircleMoveKeepDist::init_);
BOTW_EXPORT(0x0241f914, &TargetCircleMoveKeepDist::enter_);
BOTW_EXPORT(0x0241f9ec, &TargetCircleMoveKeepDist::calc_);
BOTW_EXPORT(0x0241f9f0, &TargetCircleMoveKeepDist::leave_);
BOTW_EXPORT(0x0241fb44, &TargetCircleMoveKeepDist::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
