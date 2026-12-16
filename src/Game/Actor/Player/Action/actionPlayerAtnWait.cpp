// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAtnWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct AtnWaitPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
};
BOTW_CHECK_OFFSET(AtnWaitPlayerView, mSub394, 0x394);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

bool PlayerAtnWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe50u, 0x10490ec4u, 0x101c869cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c868cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c867cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c866cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c865cu>>(type);
}

void PlayerAtnWait::loadParams_() { getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng"); }

void PlayerAtnWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x8000000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_3 | 0x10000000u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_4 | 4u)));
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_5 | 0x80u)));
    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_6 | 0x10u)));
    u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_7 | 0x200u)));
    u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_8 | 0x20u)));
    u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_9 | 0x400000u)));
    u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_10 | 0x2000u)));
    u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_11 | 0x4000u)));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, static_cast<u8>(0u));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, 1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, 0.0f);
}

void PlayerAtnWait::leave_() {
    auto* player = reinterpret_cast<AtnWaitPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101c86c0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), detail::readGlobal<f32>(0x101c86bcu));
}

BOTW_EXPORT(0x02c6161c, &PlayerAtnWait::enter_);
BOTW_EXPORT(0x02c61bfc, &PlayerAtnWait::leave_);
BOTW_EXPORT(0x02c61d1c, &PlayerAtnWait::loadParams_);
BOTW_EXPORT(0x02c62020, &PlayerAtnWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c62160, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c615b0, &constructActionWithPad<PlayerAtnWait, 0x101c86f0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
