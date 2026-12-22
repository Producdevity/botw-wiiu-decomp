// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceSetMtxFromPlayer.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};

struct BaseProcLinkView {
    gptr<void> mBaseProcUnit;
    be<s32> mId;
    u8 mFlag8;
};
BOTW_CHECK_OFFSET(BaseProcLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(BaseProcLinkView, mFlag8, 0x08);

struct ScopedActorLink {
    u8 flag0{};
    BOTW_PAD(0x01, 3);
    be<u32> field4{};
    u8 flag8{};
    BOTW_PAD(0x09, 3);
};

} // namespace

void ForceSetMtxFromPlayer::calc_() {
    void* player_mgr = detail::readGlobalPtr(0x10463f38u);
    if (!player_mgr) {
        return;
    }

    botw::GuestLocal<ScopedActorLink> actor_link{};
    actor_link->flag0 = 0u;
    actor_link->field4 = 0u;
    actor_link->flag8 = 0u;

    auto* link = detail::fieldPtr<BaseProcLinkView>(player_mgr, 0x34);
    if (static_cast<s32>(link->mId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), nullptr);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mBaseProcUnit));
        void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mBaseProcUnit),
                                            static_cast<u32>(static_cast<s32>(link->mId)),
                                            static_cast<u32>(link->mFlag8));
        if (proc) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1004a520u);
            }
            void* cast_actor = proc;
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                cast_actor = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), cast_actor);
        }
        if (lock) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    }

    if (static_cast<u32>(actor_link->field4) != 0u) {
        const auto* player_mtx = botw::abi::call<const Matrix34Buf*>(0x030e3a9cu, actor_link.ptr());
        botw::GuestLocal<Matrix34Buf> mtx{};
        for (s32 i = 0; i < 12; ++i) {
            mtx->m[i] = player_mtx->m[i];
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x2ac, mtx.ptr(), 0u, 1u);
    }

    botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
}

bool ForceSetMtxFromPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488794u, 0x10488798u, 0x1004a510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a4f0u>>(type);
}

BOTW_EXPORT(0x021e07b8, &constructAction<ForceSetMtxFromPlayer, 0x1004a544u>);
BOTW_EXPORT(0x021e087c, &ForceSetMtxFromPlayer::calc_);
BOTW_EXPORT(0x021e081c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e0ccc, &ForceSetMtxFromPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
