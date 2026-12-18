// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastBeamMove.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void GanonBeastBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023ba388u, this, params);
    detail::writeField<s32>(this, 0x214, detail::readField<s32>(detail::ptrOf(mRestNumMax_s), 0x0));

    void* actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 az = detail::readField<f32>(actor, 0x224);

    const void* player_pos = botw::abi::call<const void*>(0x02b62a40u);
    const f32 dz = detail::readField<f32>(player_pos, 0x8) - az;
    const f32 dx = detail::readField<f32>(player_pos, 0x0) - ax;
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    f32 inv = 0.0f;
    if (dist_sq > 0.0f)
        inv = detail::rsqrtFast(dist_sq);

    const f32 half_dist = (inv * dist_sq) * 0.5f;
    const f32 min_limit = detail::readField<f32>(detail::ptrOf(mRestDistMinLimit_s), 0x0);
    const f32 max_limit = detail::readField<f32>(detail::ptrOf(mRestDistLimit_s), 0x0);
    f32 rest_dist;
    if (half_dist < min_limit)
        rest_dist = min_limit;
    else
        rest_dist = half_dist > max_limit ? max_limit : half_dist;
    detail::writeField<f32>(this, 0x208, rest_dist);

    if (detail::readGlobal<u32>(0x1048797cu) == 0u) {
        detail::writeGlobal<u32>(0x1048797cu, 1u);
        detail::writeGlobal<u32>(0x10488f7cu, 0x1005f280u);
    }
    void* cur_actor = detail::ptrOf(mActor);
    if (cur_actor != nullptr &&
        detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x10488f7cu)) != 0u) {
        void* a = detail::ptrOf(mActor);
        detail::writeField<f32>(this, 0x1fc, detail::readField<f32>(a, 0x204));
        detail::writeField<f32>(this, 0x200, detail::readField<f32>(a, 0x214));
        detail::writeField<f32>(this, 0x204, detail::readField<f32>(a, 0x224));
    }

    detail::writeField<f32>(this, 0x20c,
                            detail::readField<f32>(detail::ptrOf(mRestDistMinLimit_s), 0x0));
    detail::writeField<u8>(this, 0x218, 0u);
    detail::writeField<s32>(this, 0x210,
                            detail::readField<s32>(detail::ptrOf(mRestDistTime_s), 0x0));
}

void GanonBeastBeamMove::loadParams_() {
    botw::abi::call<void>(0x023ba6f0u, this); // uking::action::SimpleLineBeam::loadParams_
    getStaticParam(&mRestDistTime_s, "RestDistTime");
    getStaticParam(&mRestDistTimeAdd_s, "RestDistTimeAdd");
    getStaticParam(&mRestNumMax_s, "RestNumMax");
    getStaticParam(&mRestDistLimit_s, "RestDistLimit");
    getStaticParam(&mRestDistMinLimit_s, "RestDistMinLimit");
    getStaticParam(&mRestDistInterval_s, "RestDistInterval");
    getStaticParam(&mRestActor_s, "RestActor");
}

bool GanonBeastBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f78u, 0x10488f74u, 0x1005f250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488f70u, 0x10488f6cu, 0x1005f200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f1f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f1e0u>>(type);
}

void GanonBeastBeamMove::leave_() { botw::abi::tail_call<void>(0x023ba638u, this); }

BOTW_EXPORT(0x0223d8f8, &GanonBeastBeamMove::enter_);
BOTW_EXPORT(0x0223e180, &GanonBeastBeamMove::leave_);
BOTW_EXPORT(0x0223e184, &GanonBeastBeamMove::loadParams_);

BOTW_EXPORT(0x0223d82c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023ba32cu>);
BOTW_EXPORT(0x0223e3b4, &GanonBeastBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
