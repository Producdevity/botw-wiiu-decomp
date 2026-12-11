// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckAreaTransition.h"

#include <cmath>

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct BaseProcLinkView {
    gptr<void> mProc;
    be<s32> mId;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(BaseProcLinkView, 0x0c);

struct PlayerInfoLinkView {
    BOTW_PAD(0x00, 0x34);
    BaseProcLinkView mPlayerLink;
};
BOTW_CHECK_OFFSET(PlayerInfoLinkView, mPlayerLink, 0x34);

struct ActorVtablePosView {
    BOTW_PAD(0x000, 0x0e8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x0ec, 0x118);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x00c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x00c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorVtablePosView, mVtable, 0x0e8);
BOTW_CHECK_OFFSET(ActorVtablePosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorVtablePosView, mPosZ, 0x224);

struct ActorLinkLocal {
    u8 mByte0;
    BOTW_PAD(0x01, 3);
    gptr<void> mActor;
    u8 mByte8;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct Matrix34View {
    be<f32> m[12];
};
BOTW_CHECK_SIZE(Matrix34View, 0x30);

struct Matrix33Local {
    be<f32> m[9];
};
BOTW_CHECK_SIZE(Matrix33Local, 0x24);

struct Vec3Local {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};
BOTW_CHECK_SIZE(Vec3Local, 0x0c);
#endif
} // namespace

s32 CheckAreaTransition::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ActorLinkLocal> link;
    link->mByte0 = 0u;
    link->mActor = gptr<void>::from_raw(0u);
    link->mByte8 = 0u;

    auto* player_info = static_cast<PlayerInfoLinkView*>(
        *botw::guest_to_host<gptr<PlayerInfoLinkView>>(0x10463f38u));
    auto* player_link = &player_info->mPlayerLink;

    s32 has_player = 0;
    if (static_cast<s32>(player_link->mId) == -1) {
        botw::abi::call<s32>(0x031f9dc0u, link.ptr(), nullptr);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 0;
    }

    void* lock = botw::abi::call<void*>(0x0378d87cu, player_link->mProc.get());
    auto* proc = botw::abi::call<ActorVtablePosView*>(0x0378d8dcu, player_link->mProc.get(),
                                                      static_cast<s32>(player_link->mId),
                                                      static_cast<u32>(player_link->mFlag));
    if (proc) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10485cd8u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10485cdcu);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1018b300u;
        }
        if (botw::abi::call<s32>(static_cast<u32>(proc->mVtable[3]), proc, rtti) == 0)
            proc = nullptr;
        has_player = botw::abi::call<s32>(0x031f9dc0u, link.ptr(), proc);
    }
    if (lock)
        botw::abi::call<void>(0x030bb69cu, lock);

    if (has_player == 0) {
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 0;
    }

    const auto* mtx_ptr = botw::abi::call<const Matrix34View*>(0x030e3a9cu, link.ptr());
    Matrix34View mtx = *mtx_ptr;
    const f32 player_x = static_cast<f32>(mtx.m[3]);
    const f32 player_z = static_cast<f32>(mtx.m[11]);

    const s32 cur_param = static_cast<s32>(*mCurrentAreaNo);
    const bool invert_cur = cur_param < 0;
    const s32 target_cur = invert_cur ? -cur_param : cur_param;

    auto* area_mgr = static_cast<u8*>(*botw::guest_to_host<gptr<u8>>(0x1046d6acu));
    if (!area_mgr) {
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 0;
    }

    const auto* actor = reinterpret_cast<const ActorVtablePosView*>(mActor.get());
    const s32 cur_area =
        botw::abi::call<s32>(0x032af85cu, area_mgr, area_mgr + 0x114,
                             static_cast<f32>(actor->mPosX), static_cast<f32>(actor->mPosZ));
    if ((cur_area == target_cur) == invert_cur) {
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 0;
    }

    const s32 post_param = static_cast<s32>(*mPostAreaNo);
    const bool invert_post = post_param < 0;
    const s32 target_post = invert_post ? -post_param : post_param;

    f32 dir_x = static_cast<f32>(mtx.m[2]);
    f32 dir_y = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018b4fcu));
    f32 dir_z = static_cast<f32>(mtx.m[10]);

    const f32 sq = std::fma(dir_x, dir_x, dir_z * dir_z);
    const f32 eps = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018b4fcu));
    const f32 dist = static_cast<f32>(*mCheckDistFront);
    if (sq > eps) {
        const f32 inv_len = 1.0f / std::sqrt(sq);
        dir_x *= inv_len;
        dir_y *= inv_len;
        dir_z *= inv_len;
    }
    dir_x *= dist;
    dir_y *= dist;
    dir_z *= dist;

    const f32 c_scale = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018b508u));
    const f32 c_step = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018b50cu));
    const f32 zero = eps;

    for (s32 i = 0; i < 7; ++i) {
        botw::GuestLocal<Vec3Local> angles;
        angles->x = zero;
        angles->y = (static_cast<f32>(i) * c_step) * c_scale;
        angles->z = zero;

        botw::GuestLocal<Matrix33Local> rot{};
        botw::abi::call<void>(0x020344ecu, rot.ptr(), angles.ptr());

        const f32 rx = std::fma(
            static_cast<f32>(rot->m[2]), dir_z,
            std::fma(static_cast<f32>(rot->m[0]), dir_x, static_cast<f32>(rot->m[1]) * dir_y));
        const f32 rz = std::fma(
            static_cast<f32>(rot->m[8]), dir_z,
            std::fma(static_cast<f32>(rot->m[6]), dir_x, static_cast<f32>(rot->m[7]) * dir_y));

        const f32 check_x = player_x + rx;
        const f32 check_z = player_z + rz;
        const s32 area =
            botw::abi::call<s32>(0x032af85cu, area_mgr, area_mgr + 0x114, check_x, check_z);
        if ((area == target_post) != invert_post) {
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
            return 1;
        }
    }

    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
    return 0;
#else
    return 0;
#endif
}

void CheckAreaTransition::loadParams() {
    callParamLookup(&mCheckDistFront, 0x0314b194u, "CheckDistFront");
    getDynamicParam(&mCurrentAreaNo, "CurrentAreaNo");
    getDynamicParam(&mPostAreaNo, "PostAreaNo");
}

void CheckAreaTransition::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CurrentAreaNo");
    loadInt(arg.param_accessor, "PostAreaNo");
}

BOTW_EXPORT(0x02a4b930, &CheckAreaTransition::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a4bde4, void (CheckAreaTransition::*)(const evfl::QueryArg&),
                     &CheckAreaTransition::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4be6c, void (CheckAreaTransition::*)(), &CheckAreaTransition::loadParams);

} // namespace uking::query
