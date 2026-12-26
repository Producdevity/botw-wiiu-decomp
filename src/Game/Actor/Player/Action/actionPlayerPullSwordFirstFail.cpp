// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPullSwordFirstFail.h"
#include <limits>
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerPullSwordFirstFail::loadParams_() {
    getStaticParam(&mFirstFailureWait_s, "FirstFailureWait");
}

bool PlayerPullSwordFirstFail::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffd4u, 0x10491074u, 0x101d5e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d5e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5e4cu>>(type);
}

bool PlayerPullSwordFirstFail::isChangeable() const { return false; }

void PlayerPullSwordFirstFail::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_1 | 0x80u)));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mFirstFailureWait_s), 0x0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, fval_2);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, fval_2);
}

void PlayerPullSwordFirstFail::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370e02cu, val_1);
}

void PlayerPullSwordFirstFail::calc_() {
    constexpr u32 kFailAS = 0x101d5ea8u;
    constexpr u32 kUpdateTimer = 0x037924b4u;
    constexpr u32 kGetCurrentASName = 0x0370e458u;
    constexpr u32 kIsASFinished = 0x0370e3bcu;
    constexpr f32 kEpsilon = std::numeric_limits<f32>::epsilon();
    auto* player = actor::actorView(mActor);
    auto* wait_timer = detail::fieldPtr<be<f32>>(player, 0x12fc);
    if (*wait_timer > kEpsilon)
        botw::abi::call<void>(kUpdateTimer, wait_timer);

    botw::GuestLocal<sead::SafeString> fail_as(sead::SafeString::fromGuestAddr(kFailAS));
    const auto* current_as = botw::abi::call<const sead::SafeString*>(
        kGetCurrentASName, detail::ptrOf(player->mASList), 0, 0);
    if (current_as->isEqual(*fail_as)) {
        if (botw::abi::call<u32>(kIsASFinished, detail::ptrOf(player->mASList), 0, 0) != 0u)
            detail::setFailed(this);
    } else if (!(*wait_timer > kEpsilon)) {
        botw::abi::call<void>(0x0370e148u, detail::ptrOf(player->mASList), fail_as.ptr(), -1.0f);
    }
}

BOTW_EXPORT(0x02cbfef8, &PlayerPullSwordFirstFail::enter_);
BOTW_EXPORT(0x02cc00fc, &PlayerPullSwordFirstFail::leave_);
BOTW_EXPORT(0x02cc0108, &PlayerPullSwordFirstFail::loadParams_);

BOTW_EXPORT(0x02cc040c, &PlayerPullSwordFirstFail::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc054c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc05a0, &PlayerPullSwordFirstFail::isChangeable);

BOTW_EXPORT(0x02cbfe8c,
            &constructActionWithPad<PlayerPullSwordFirstFail, 0x101d5ee4u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cbff70, &PlayerPullSwordFirstFail::calc_);

} // namespace uking::action
