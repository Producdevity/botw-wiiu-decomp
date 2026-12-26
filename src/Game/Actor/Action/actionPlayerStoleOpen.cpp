// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerStoleOpen.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerStoleOpen::loadParams_() {
    botw::abi::call<void>(0x02118ee8u, this); // base::loadParams_
    getStaticParam(&mEnlargeSpd_s, "EnlargeSpd");
}

bool PlayerStoleOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0d4u, 0x1048a0d8u, 0x1008ede8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487a38u, 0x10487a3cu, 0x1008edd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487a28u, 0x10487a2cu, 0x1008edc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008edb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ed98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ed88u>>(type);
}

void PlayerStoleOpen::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02118dd0u, this);
    detail::writeField<f32>(this, 0x90, 0.0f);
    void* ptr_1 = detail::fieldPtr(detail::globalPtr(0x10550000u), -0x6230);
    f32 fval_2 = detail::readField<f32>(ptr_1, 0x0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x274, fval_2);
    f32 fval_3 = detail::readField<f32>(ptr_1, 0x4);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x278, fval_3);
    f32 fval_4 = detail::readField<f32>(ptr_1, 0x8);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x27c, fval_4);
    detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
}

void PlayerStoleOpen::calc_() {
    botw::abi::call<void>(0x02118e94u, this);
    const f32 spd = static_cast<f32>(*detail::ptrOf(mEnlargeSpd_s));
    f32 scale = detail::readField<f32>(this, 0x90) + spd;
    const f32 max_scale = detail::readGlobal<f32>(0x1008edfcu);
    if (scale > max_scale) {
        scale = max_scale;
    }
    detail::writeField<f32>(this, 0x90, scale);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x27c, scale);
    detail::writeField<f32>(actor, 0x278, scale);
    detail::writeField<f32>(actor, 0x274, scale);

    void* param_actor = botw::abi::call<void*>(0x02b62ba8u);
    void* found = botw::abi::call<void*>(0x0378de50u, param_actor, 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x1008eda8u);
    }
    if (found != nullptr &&
        detail::vcallAt<u32>(found, 0xe8, 0xc, detail::globalPtr(0x10485cdcu)) != 0u) {
        botw::abi::call<void>(0x0339f71cu, detail::ptrOf(mActor), found);
    } else {
        botw::abi::call<void>(0x0339f71cu, detail::ptrOf(mActor), nullptr);
    }

    void* mgr = detail::readGlobalPtr(0x1046cd00u);
    void* obj = detail::readPtr(mgr, 0x90);
    if (obj != nullptr) {
        const auto* vec_ptr = detail::vcallAt<const sead::Vector4f*>(obj, 0x00, 0x25c);
        botw::GuestLocal<sead::Vector4f> vec(*vec_ptr);
        if (botw::abi::call<u32>(0x030c05bcu, detail::fieldPtr(this, 0x94), vec.ptr()) == 0u) {
            void* cur_actor = detail::ptrOf(mActor);
            void* ctx = detail::readGlobalPtr(0x1046f37cu);
            void* sub_330 = detail::readPtr(cur_actor, 0x330);
            botw::abi::call<void>(0x033ed9b8u, ctx, sub_330, vec.ptr());
            auto* dst = detail::fieldPtr<sead::Vector4f>(this, 0x94);
            dst->x = vec->x;
            dst->y = vec->y;
            dst->w = vec->w;
            dst->z = vec->z;
        }
        const f32 result = detail::vcallAt<f32>(obj, 0x00, 0x264);
        botw::abi::call<void>(0x037b13acu, detail::ptrOf(mActor), result);
        const f32 result_2 = detail::vcallAt<f32>(obj, 0x00, 0x26c);
        botw::abi::call<void>(0x037b13c8u, detail::ptrOf(mActor), result_2);
        if (detail::vcallAt<u32>(obj, 0x00, 0xe4) == 0u) {
            void* cur_actor = detail::ptrOf(mActor);
            detail::writeField<u32>(cur_actor, 0x364,
                                    detail::readField<u32>(cur_actor, 0x364) | 1u);
        }
    }
}

BOTW_EXPORT(0x0235e760, &PlayerStoleOpen::enter_);
BOTW_EXPORT(0x0235e7c0, &PlayerStoleOpen::calc_);
BOTW_EXPORT(0x0235e9b8, &PlayerStoleOpen::loadParams_);

BOTW_EXPORT(0x0235eb08, &PlayerStoleOpen::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
