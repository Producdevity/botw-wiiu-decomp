// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWildHorseCreate.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

struct HorseInfoMgrView {
    BOTW_PAD(0x00, 0x11c);
    be<u32> mInitialized{};
};
BOTW_CHECK_OFFSET(HorseInfoMgrView, mInitialized, 0x11c);

} // namespace

bool WildHorseCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aff8u, 0x1048affcu, 0x100bc970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc950u>>(type);
}

void WildHorseCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* mgr = detail::readGlobalPtr<HorseInfoMgrView>(0x1047c318u);
    if (!mgr || static_cast<u32>(mgr->mInitialized) == 0)
        return;
    botw::GuestLocal<sead::SafeString> name(horse_detail::rodataStr<0x100bca20u>("GameRomHorse01"));
    f32 radius = botw::abi::call<f32>(0x03143a18u, name.ptr(), 1.0f);
    mCreateRadiusSq = radius * radius;
}

void WildHorseCreate::notifyHorses() {
    const s32 count = static_cast<s32>(mActorLinks.mSize);
    for (s32 i = 0; i < count; ++i) {
        ActorLinkView* link = &mActorLinks[static_cast<u32>(i)];
        botw::GuestLocal<std::array<u8, 12>> ref_buf;
        std::memset(ref_buf.ptr(), 0, sizeof(std::array<u8, 12>));

        const s32 id = static_cast<s32>(link->id);
        if (id == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref_buf.ptr(), nullptr);
            botw::abi::call<void>(0x031f9d70u, ref_buf.ptr(), 2u);
            continue;
        }

        void* mgr = detail::ptrOf(link->mgr);
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr, id, link->flag);
        void* acquired = nullptr;
        if (target != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x100bc9e8u);
            }
            if (detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                target = nullptr;
            acquired = botw::abi::call<void*>(0x031f9dc0u, ref_buf.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
        if (acquired != nullptr) {
            botw::GuestLocal<be<u32>> msg_type(0x03800017u);
            void* receiver = botw::abi::call<void*>(0x030e0414u, ref_buf.ptr());
            botw::abi::call<void>(0x03799f3cu, detail::ptrOf(mActor), receiver, msg_type.ptr(), 0u,
                                  1u);
        }
        botw::abi::call<void>(0x031f9d70u, ref_buf.ptr(), 2u);
    }
}

void WildHorseCreate::calc_() {
    switch (static_cast<u32>(mState)) {
    case 0: {
        const f32 dist_sq = botw::abi::call<f32>(0x024640e4u, detail::ptrOf(mActor));
        if (!(dist_sq < static_cast<f32>(mCreateRadiusSq)))
            return;
        if (botw::abi::call<u32>(0x024643e0u, this) != 0u) {
            mState = 1u;
            return;
        }
        mState = 4u;
        break;
    }
    case 1: {
        const s32 count = static_cast<s32>(mCreateRequests.mSize);
        for (s32 i = 0; i < count; ++i) {
            if (botw::abi::call<u32>(0x0378c788u, &mCreateRequests[static_cast<u32>(i)]) == 0u &&
                botw::abi::call<u32>(0x0378c7b0u, &mCreateRequests[static_cast<u32>(i)]) == 0u) {
                return;
            }
        }
        if (botw::abi::call<u32>(0x024648b8u, this) != 0u) {
            mState = 2u;
            return;
        }
        mState = 4u;
        break;
    }
    case 2: {
        const f32 dist_sq = botw::abi::call<f32>(0x024640e4u, detail::ptrOf(mActor));
        if (!(dist_sq > static_cast<f32>(mCreateRadiusSq)))
            return;
        notifyHorses();
        mState = 3u;
        break;
    }
    case 3: {
        const s32 count = static_cast<s32>(mActorLinks.mSize);
        for (s32 i = 0; i < count; ++i) {
            if (botw::abi::call<u32>(0x0378da88u, &mActorLinks[static_cast<u32>(i)]) != 0u)
                return;
        }
        mState = 0u;
        break;
    }
    default:
        break;
    }
}

void WildHorseCreate::loadParams_() {
    getStaticParam(&mMinCreateNum_s, "MinCreateNum");
    getStaticParam(&mMaxCreateNum_s, "MaxCreateNum");
    getMapUnitParam(&mWildHorseCreateNum_m, "WildHorseCreateNum");
}

BOTW_EXPORT(0x02464070, &WildHorseCreate::enter_);
BOTW_EXPORT(0x02464a80, &WildHorseCreate::calc_);
BOTW_EXPORT(0x02465344, &WildHorseCreate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02464f10, &WildHorseCreate::loadParams_);

} // namespace uking::action
