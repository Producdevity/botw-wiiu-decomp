// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSunMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SunMovePosState {
    sead::Vector3f pos{};
    BOTW_PAD(0x0c, 0x48);
};
BOTW_CHECK_SIZE(SunMovePosState, 0x54);

} // namespace

bool SunMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa10u, 0x1048aa14u, 0x100ab3f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab3e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab3d4u>>(type);
}

void SunMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x1046f37cu);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x033ee718u, gval_1, val_2);
    auto* gval_3 = detail::readGlobalPtr(0x1046f37cu);
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x033ee8d0u, gval_3, val_4, 0u);
}

void SunMove::calc_() {
    void* const mgr_sub = detail::fieldPtr(detail::readGlobalPtr(0x1046f428u), 0xaf4);
    auto readElem1 = []() -> void* {
        void* mgr = detail::readGlobalPtr(0x1047be88u);
        if (detail::readField<u32>(mgr, 0x45c) > 1u)
            return detail::readPtr(detail::readPtr(mgr, 0x464), 4);
        return nullptr;
    };
    auto readElem0 = []() -> void* {
        void* mgr = detail::readGlobalPtr(0x1047be88u);
        if (detail::readField<u32>(mgr, 0x45c) != 0u)
            return detail::readPtr(detail::readPtr(mgr, 0x464), 0);
        return nullptr;
    };

    const u32 u1 = detail::readField<u32>(readElem1(), 0x207c);
    const u32 u2 = detail::readField<u32>(readElem1(), 0x207c);
    const u32 u3 = detail::readField<u32>(readElem1(), 0x207c);

    botw::GuestLocal<std::array<be<u32>, 12>> mtx;
    const void* actor_mtx_src = detail::ptrOf(mActor);
    for (s32 i = 0; i < 12; ++i)
        (*mtx)[static_cast<u32>(i)] = detail::readField<u32>(actor_mtx_src, 0x1f8 + i * 4);

    const f32 sun_time = botw::abi::call<f32>(0x03661b00u, readElem0());
    botw::GuestLocal<SunMovePosState> pos_state;
    botw::abi::call<void>(0x030bedb8u, mgr_sub, pos_state.ptr());

    const f32 min_time = detail::readGlobal<f32>(0x100ab404u);
    const f32 max_time = detail::readGlobal<f32>(0x100ab408u);
    f32 dir_x = 0.0f;
    f32 dir_y = 0.0f;
    f32 dir_z = 0.0f;

    if (sun_time < min_time || sun_time > max_time) {
        void* const elem1_axis = readElem1();
        botw::GuestLocal<sead::Vector3f> axis;
        detail::writeField<u32>(axis.ptr(), 0x0, detail::readField<u32>(elem1_axis, 0x20f8));
        detail::writeField<u32>(axis.ptr(), 0x4, detail::readField<u32>(elem1_axis, 0x20fc));
        detail::writeField<u32>(axis.ptr(), 0x8, detail::readField<u32>(elem1_axis, 0x2100));

        const f32 angle = -(((sun_time - min_time) / detail::readGlobal<f32>(0x100ab410u)) *
                            detail::readGlobal<f32>(0x100ab414u));
        botw::GuestLocal<std::array<be<f32>, 9>> rot_mtx;
        botw::abi::call<void>(0x0203d528u, rot_mtx.ptr(), axis.ptr(), angle);

        const f32 v0 = detail::readGlobal<f32>(0x100ab3d0u);
        const f32 v1 = detail::readGlobal<f32>(0x100ab40cu);
        const f32 v2 = v1;
        dir_x = -std::fmaf(
            static_cast<f32>((*rot_mtx)[2]), v2,
            std::fmaf(static_cast<f32>((*rot_mtx)[0]), v0, static_cast<f32>((*rot_mtx)[1]) * v1));
        dir_y = -std::fmaf(
            static_cast<f32>((*rot_mtx)[5]), v2,
            std::fmaf(static_cast<f32>((*rot_mtx)[3]), v0, static_cast<f32>((*rot_mtx)[4]) * v1));
        dir_z = -std::fmaf(
            static_cast<f32>((*rot_mtx)[8]), v2,
            std::fmaf(static_cast<f32>((*rot_mtx)[6]), v0, static_cast<f32>((*rot_mtx)[7]) * v1));
    } else {
        void* const elem1_dir = readElem1();
        dir_x = detail::readField<f32>(elem1_dir, 0x10);
        dir_y = detail::readField<f32>(elem1_dir, 0x14);
        dir_z = detail::readField<f32>(elem1_dir, 0x18);
    }

    const f32 scale = detail::readField<f32>(readElem1(), 0x206c);
    const f32 scaled_x = dir_x * scale;
    const f32 scaled_y = dir_y * scale;
    const f32 scaled_z = dir_z * scale;
    (*mtx)[3] = std::bit_cast<u32>(static_cast<f32>(pos_state->pos.x) + scaled_x);
    (*mtx)[7] = std::bit_cast<u32>(static_cast<f32>(pos_state->pos.y) + scaled_y);
    (*mtx)[11] = std::bit_cast<u32>(static_cast<f32>(pos_state->pos.z) + scaled_z);
    botw::abi::call<void>(0x03798598u, detail::ptrOf(mActor), mtx.ptr());

    const f32 vis_min = detail::readGlobal<f32>(0x100ab418u);
    const f32 vis_max = detail::readGlobal<f32>(0x100ab41cu);
    void* const actor = detail::ptrOf(mActor);
    if (sun_time < vis_min || sun_time > vis_max) {
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 1u);
    } else {
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xfffffffeu);
    }

    void* const actor_out = detail::ptrOf(mActor);
    detail::writeField<u32>(actor_out, 0x274, u1);
    detail::writeField<u32>(actor_out, 0x278, u2);
    detail::writeField<u32>(actor_out, 0x27c, u3);
}

BOTW_EXPORT(0x02404e34, &SunMove::enter_);
BOTW_EXPORT(0x02404e8c, &SunMove::calc_);
BOTW_EXPORT(0x02404d74, &constructAction<SunMove, 0x100ab428u>);
BOTW_EXPORT(0x02404dd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024053f8, &SunMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
