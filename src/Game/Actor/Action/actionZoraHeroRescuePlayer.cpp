// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionZoraHeroRescuePlayer.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct ZoraActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ZoraActorRef, 0x0c);

struct ZoraMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(ZoraMatrix34, 0x30);

struct ZoraMoveArg {
    be<u32> mMode{};
    BOTW_PAD(0x04, 0x0c);
    ZoraMatrix34 mMtx{};
};
BOTW_CHECK_SIZE(ZoraMoveArg, 0x40);
BOTW_CHECK_OFFSET(ZoraMoveArg, mMtx, 0x10);

} // namespace

bool ZoraHeroRescuePlayer::oneShot_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<ZoraActorRef> ref{};
    if (botw::abi::call<u32>(0x02d41c94u, ref.ptr()) == 0u) {
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        return true;
    }

    const auto* mtx_ptr = botw::abi::call<const ZoraMatrix34*>(0x030e3a9cu, ref.ptr());
    botw::GuestLocal<sead::Vector3f> pos{};
    pos->x = static_cast<f32>(mtx_ptr->m[0][3]);
    pos->y = static_cast<f32>(mtx_ptr->m[1][3]);
    pos->z = static_cast<f32>(mtx_ptr->m[2][3]);

    const f32 f_val = detail::readGlobal<f32>(0x100be698u);
    botw::GuestLocal<sead::Vector3f> out_pos{};
    if (botw::abi::call<u32>(0x030e2934u, ref.ptr()) != 0u &&
        botw::abi::call<u32>(0x0246ea50u, this, pos.ptr(), out_pos.ptr()) != 0u) {
        if (void* body = botw::abi::call<void*>(0x037966a8u, actor); body != nullptr) {
            const auto* src_mtx = botw::abi::call<const ZoraMatrix34*>(0x030e3a9cu, ref.ptr());
            botw::GuestLocal<ZoraMoveArg> arg{};
            for (u32 r = 0; r < 3u; ++r)
                for (u32 c = 0; c < 4u; ++c)
                    arg->mMtx.m[r][c] = static_cast<f32>(src_mtx->m[r][c]);
            arg->mMode = 3u;
            arg->mMtx.m[0][3] = static_cast<f32>(out_pos->x);
            arg->mMtx.m[1][3] = static_cast<f32>(out_pos->y);
            arg->mMtx.m[2][3] = static_cast<f32>(out_pos->z);
            botw::abi::call<void>(0x0344ba94u, body, &arg->mMode);
            botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
            botw::abi::call<void>(0x0344afc8u, body, detail::globalPtr(0x10549dd0u));
            botw::abi::call<void>(0x03448b44u, body, f_val);
            botw::abi::call<void>(0x0339e2fcu, actor, &arg->mMtx);
        }

        if (botw::abi::call<u32>(0x0378af4cu, actor) == 0u &&
            botw::abi::call<u32>(0x030e29d8u, ref.ptr()) == 0u) {
            botw::abi::call<void>(0x030e5958u, ref.ptr(), actor, 0u);
            if (auto* unit_slot =
                    reinterpret_cast<gptr<void>*>(detail::ptrOf(mZoraHeroShowMsgUnit_a));
                unit_slot != nullptr) {
                void* unit = detail::ptrOf(*unit_slot);
                if (detail::readGlobal<u32>(0x1048b07cu) == 0u) {
                    detail::writeGlobal<u32>(0x1048b07cu, 1u);
                    detail::writeGlobal<u32>(0x1048b078u, 0x100be688u);
                }
                if (unit != nullptr &&
                    detail::vcallAt<u32>(unit, 0x00, 0x0c, detail::globalPtr(0x1048b078u)) != 0u) {
                    botw::abi::call<void>(0x02b855c8u, reinterpret_cast<u8*>(unit) + 4, 6u, 1u);
                }
            }
        }
    } else {
        botw::abi::call<void>(0x0246ef48u, this, pos.ptr(), out_pos.ptr());
        botw::GuestLocal<sead::Vector3f> safe_pos{};
        if (botw::abi::call<u32>(0x0246ea50u, this, out_pos.ptr(), safe_pos.ptr()) != 0u) {
            safe_pos->y = static_cast<f32>(safe_pos->y) - detail::readGlobal<f32>(0x100be6bcu);
            if (void* body = botw::abi::call<void*>(0x037966a8u, actor); body != nullptr) {
                botw::abi::call<void>(0x0344b8e4u, body, safe_pos.ptr());
                botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
                botw::abi::call<void>(0x0344afc8u, body, detail::globalPtr(0x10549dd0u));
                botw::abi::call<void>(0x03448b44u, body, f_val);
                botw::abi::call<void>(0x02b16f24u, body);
            }
        }
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    return true;
}

void ZoraHeroRescuePlayer::loadParams_() {
    getAITreeVariable(&mZoraHeroShowMsgUnit_a, "ZoraHeroShowMsgUnit");
}

bool ZoraHeroRescuePlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b074u, 0x1048b070u, 0x100be678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be658u>>(type);
}

BOTW_EXPORT(0x0246e990, &constructAction<ZoraHeroRescuePlayer, 0x100be6f4u>);
BOTW_EXPORT(0x0246e9fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246f194, &ZoraHeroRescuePlayer::oneShot_);
BOTW_EXPORT(0x0246f464, &ZoraHeroRescuePlayer::loadParams_);
BOTW_EXPORT(0x0246f7bc, &ZoraHeroRescuePlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
