// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerKokkoGlide.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct KokkoGlidePlayerView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x12fc - 0x8e4);
    be<f32> mTimerA{};
    be<f32> mTimerB{};
    be<f32> mTimerC{};
};
BOTW_CHECK_OFFSET(KokkoGlidePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(KokkoGlidePlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(KokkoGlidePlayerView, mTimerA, 0x12fc);
BOTW_CHECK_OFFSET(KokkoGlidePlayerView, mTimerB, 0x1300);
BOTW_CHECK_OFFSET(KokkoGlidePlayerView, mTimerC, 0x1304);

} // namespace

void PlayerKokkoGlide::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02cb7aacu, this, params);
    auto* player = reinterpret_cast<KokkoGlidePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x00010000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x204u;
    const f32 blend = detail::readGlobal<f32>(0x101d2048u);
    botw::abi::call<void>(0x02d4b4f8u, detail::ptrOf(mActor), detail::globalPtr(0x101d204cu), 0u,
                          blend);
    player = reinterpret_cast<KokkoGlidePlayerView*>(detail::ptrOf(mActor));
    const f32 no_energy =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mNoEnergyTime_s))));
    player->mTimerC = blend;
    player->mTimerB = no_energy;
    player->mTimerA = no_energy;
    mNoEnergyFlag = 0;
    void* holder = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d704u, holder, 1u);
}

bool PlayerKokkoGlide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff74u, 0x10491014u, 0x101d2038u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ff70u, 0x10491010u, 0x101d2028u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d1ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d1fe8u>>(type);
}

void PlayerKokkoGlide::loadParams_() {
    botw::abi::call<void>(0x02cb8a48u, this);
    getStaticParam(&mEnergyGlide_s, "EnergyGlide");
    getStaticParam(&mNoEnergyTime_s, "NoEnergyTime");
}

bool PlayerKokkoGlide::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0x54);
    if (val_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02ca2a68, &PlayerKokkoGlide::isFinished);
BOTW_EXPORT(0x02ca2ac0, &PlayerKokkoGlide::enter_);
BOTW_EXPORT(0x02ca2cc8, &PlayerKokkoGlide::loadParams_);
BOTW_EXPORT(0x02ca2ffc, &PlayerKokkoGlide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca317c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
