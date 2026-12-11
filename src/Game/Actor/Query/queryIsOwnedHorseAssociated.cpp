// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsOwnedHorseAssociated.h"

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

struct HorseMgrView {
    BOTW_PAD(0x00, 0x10);
    BaseProcLinkView mOwnedHorseLink;
    BaseProcLinkView mWildHorseLink;
};
BOTW_CHECK_OFFSET(HorseMgrView, mOwnedHorseLink, 0x10);
BOTW_CHECK_OFFSET(HorseMgrView, mWildHorseLink, 0x1c);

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
#endif
} // namespace

s32 IsOwnedHorseAssociated::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* horse_mgr =
        static_cast<HorseMgrView*>(*botw::guest_to_host<gptr<HorseMgrView>>(0x1046d780u));
    if (!horse_mgr)
        return 3;

    if (*reinterpret_cast<const u8*>(mIsRidden.get()) != 0u) {
        if (botw::abi::call<s32>(0x033153acu, horse_mgr, &horse_mgr->mWildHorseLink) == 0)
            return 3;
    }

    botw::GuestLocal<ActorLinkLocal> link;
    link->mByte0 = 0u;
    link->mActor = gptr<void>::from_raw(0u);
    link->mByte8 = 0u;

    s32 has_horse = 0;
    if (static_cast<s32>(horse_mgr->mOwnedHorseLink.mId) == -1) {
        botw::abi::call<s32>(0x031f9dc0u, link.ptr(), nullptr);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 3;
    }

    void* lock = botw::abi::call<void*>(0x0378d87cu, horse_mgr->mOwnedHorseLink.mProc.get());
    auto* proc =
        botw::abi::call<ActorVtablePosView*>(0x0378d8dcu, horse_mgr->mOwnedHorseLink.mProc.get(),
                                             static_cast<s32>(horse_mgr->mOwnedHorseLink.mId),
                                             static_cast<u32>(horse_mgr->mOwnedHorseLink.mFlag));
    if (proc) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10485cd8u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10485cdcu);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1019e904u;
        }
        if (botw::abi::call<s32>(static_cast<u32>(proc->mVtable[3]), proc, rtti) == 0)
            proc = nullptr;
        has_horse = botw::abi::call<s32>(0x031f9dc0u, link.ptr(), proc);
    }
    if (lock)
        botw::abi::call<void>(0x030bb69cu, lock);

    if (has_horse == 0) {
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 3;
    }

    const auto* mtx = botw::abi::call<const Matrix34View*>(0x030e3a9cu, link.ptr());
    const f32 mx = static_cast<f32>(mtx->m[3]);
    const f32 mz = static_cast<f32>(mtx->m[11]);

    const auto* actor = reinterpret_cast<const ActorVtablePosView*>(mActor.get());
    const f32 ax = static_cast<f32>(actor->mPosX);
    const f32 az = static_cast<f32>(actor->mPosZ);

    const f32 dx = ax - mx;
    const f32 dz = az - mz;
    const f32 sq = std::fma(dx, dx, dz * dz);
    const f32 eps = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1019eb00u));
    const f32 dist = (sq > eps) ? std::sqrt(sq) : (eps * sq);
    const f32 max_dist = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1019eb0cu));
    if (!(dist < max_dist)) {
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
        return 3;
    }

    const u32 horse_type = botw::abi::call<u32>(0x032efa60u, link.ptr());
    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2);
    switch (horse_type) {
    case 3u:
        return 1;
    case 4u:
        return 4;
    case 6u:
        return 2;
    default:
        return 0;
    }
#else
    return 3;
#endif
}

void IsOwnedHorseAssociated::loadParams() { getDynamicParam(&mIsRidden, "IsRidden"); }

void IsOwnedHorseAssociated::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "IsRidden");
}

BOTW_EXPORT(0x02a9dd8c, &IsOwnedHorseAssociated::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a9e08c, void (IsOwnedHorseAssociated::*)(const evfl::QueryArg&),
                     &IsOwnedHorseAssociated::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a9e0d0, void (IsOwnedHorseAssociated::*)(),
                     &IsOwnedHorseAssociated::loadParams);

} // namespace uking::query
