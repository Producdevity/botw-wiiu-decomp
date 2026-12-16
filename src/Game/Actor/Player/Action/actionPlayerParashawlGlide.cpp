// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerParashawlGlide.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ParashawlSubActorView {
    BOTW_PAD(0x00, 0x3d8);
    gptr<void> mTransceiverId{};
};
BOTW_CHECK_OFFSET(ParashawlSubActorView, mTransceiverId, 0x3d8);

struct ParashawlPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    gptr<void> mSub398{};
    BOTW_PAD(0x39c, 0x83c - 0x39c);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8e0 - 0x844);
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x123c - 0x8e8);
    be<f32> mField123c{};
    BOTW_PAD(0x1240, 0x1298 - 0x1240);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x12bc - 0x129c);
    be<f32> mField12bc{};
    be<f32> mField12c0{};
    BOTW_PAD(0x12c4, 0x12fc - 0x12c4);
    be<f32> mTimer12fc{};
    be<f32> mTimer1300{};
    be<f32> mTimer1304{};
    BOTW_PAD(0x1308, 0x1af8 - 0x1308);
    be<f32> mField1af8{};
    BOTW_PAD(0x1afc, 0x234c - 0x1afc);
    u8 mSub234c[0x10]{};
};
BOTW_CHECK_OFFSET(ParashawlPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mField123c, 0x123c);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mField12bc, 0x12bc);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mTimer12fc, 0x12fc);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mField1af8, 0x1af8);
BOTW_CHECK_OFFSET(ParashawlPlayerView, mSub234c, 0x234c);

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

bool PlayerParashawlGlide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffc4u, 0x10491064u, 0x101d4e4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ff70u, 0x10491010u, 0x101d4e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d4e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4decu>>(type);
}

void PlayerParashawlGlide::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
    const u32 had_bit23 = (static_cast<u32>(player->mFlags8e0) >> 23) & 1u;
    botw::abi::call<void>(0x02cb7aacu, this, params);

    player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x200u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x20000u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x40000u;

    const f32 blend = detail::readGlobal<f32>(0x101d4e5cu);
    botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), blend);

    if (had_bit23 == 0u) {
        botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
        botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
    } else {
        player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00800000u;
        botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
        player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
        player->mFlags83c = static_cast<u32>(player->mFlags83c) & ~0x8u;
    }

    player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target_as(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d4e6cu)));
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    if (!safeStringsEqual(cur_as, target_as.ptr())) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d4e60u),
                              1u, blend);
    }
    mChangeable = 1;

    player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
    void* sub_obj = botw::abi::call<void*>(0x0378de50u, player->mSub234c, 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x101d4e1cu);
    }
    if (sub_obj != nullptr &&
        detail::vcallAt<u32>(sub_obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
        botw::abi::call<void>(0x0378a540u, sub_obj, 0u);
        botw::GuestLocal<be<u32>> msg_type(0x08000024u);
        auto* sub_view = reinterpret_cast<ParashawlSubActorView*>(sub_obj);
        botw::abi::call<void>(0x030e9a28u, this, detail::ptrOf(sub_view->mTransceiverId),
                              msg_type.ptr(), 0u);
    }

    player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
    const f32 no_energy_time = static_cast<f32>(*detail::ptrOf(mNoEnergyTime_s));
    player->mTimer1304 = blend;
    player->mTimer12fc = no_energy_time;
    player->mTimer1300 = no_energy_time;

    if (botw::abi::call<u32>(0x02e1a450u, 0u) != 0u ||
        botw::abi::call<u32>(0x02e26d38u, detail::readGlobalPtr(0x10467bd8u)) != 0u) {
        botw::abi::call<void>(0x02d37bc8u, detail::ptrOf(mActor));
    } else if (botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<ParashawlPlayerView*>(detail::ptrOf(mActor));
        player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x8u;
    }

    mNoEnergyFinished = 0;
    if (had_bit23 == 0u) {
        void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        botw::abi::call<void>(0x0335d704u, cam, 0u);
    }
}

void PlayerParashawlGlide::loadParams_() {
    botw::abi::call<void>(0x02cb8a48u, this);
    getStaticParam(&mEnergyGlide_s, "EnergyGlide");
    getStaticParam(&mNoEnergyTime_s, "NoEnergyTime");
}

bool PlayerParashawlGlide::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    if (static_cast<u8>(mNoEnergyFinished) != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

bool PlayerParashawlGlide::isChangeable() const { return static_cast<u8>(mChangeable) != 0; }

BOTW_EXPORT(0x02cb6c80, &PlayerParashawlGlide::isFinished);
BOTW_EXPORT(0x02cb6cd8, &PlayerParashawlGlide::enter_);
BOTW_EXPORT(0x02cb79e4, &PlayerParashawlGlide::isChangeable);
BOTW_EXPORT(0x02cb74dc, &PlayerParashawlGlide::loadParams_);
BOTW_EXPORT(0x02cb7810, &PlayerParashawlGlide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb7990, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
