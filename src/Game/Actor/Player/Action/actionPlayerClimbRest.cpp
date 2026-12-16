// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerClimbRest.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ClimbRestPlayerView {
    BOTW_PAD(0x00, 0x12a8);
    be<u8> mFlag12a8{};
};
BOTW_CHECK_OFFSET(ClimbRestPlayerView, mFlag12a8, 0x12a8);

} // namespace

void PlayerClimbRest::leave_() {
    if (botw::abi::call<u32>(0x0378da88u, mActorLink18) != 0u) {
        void* obj = botw::abi::call<void*>(0x0378de50u, mActorLink18, 0u, 0u);
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x101c98c4u);
        }
        if (obj != nullptr &&
            detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            obj = nullptr;
        }

        if (detail::readGlobal<u32>(0x10486440u) == 0u) {
            detail::writeGlobal<u32>(0x10486440u, 1u);
            detail::writeGlobal<u32>(0x104864a4u, 0x101c98e4u);
        }
        if (obj != nullptr &&
            detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u) {
            if (botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor)) != 0u) {
                detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x524, 3u, obj, 0u, 0u);
                auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
                eq[0x3c] = 0;
                auto* player = reinterpret_cast<ClimbRestPlayerView*>(detail::ptrOf(mActor));
                player->mFlag12a8 = 1;
            } else {
                const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
                detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x524, slot, obj, 0u, 0u);
                const u32 slot2 = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
                auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
                if (slot2 < 6u)
                    eq += slot2 * 16u;
                eq[0x0c] = 0;
                auto* player = reinterpret_cast<ClimbRestPlayerView*>(detail::ptrOf(mActor));
                player->mFlag12a8 = 0;
            }
        }
        botw::abi::call<void>(0x02c68bb4u, this);
    } else {
        const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
        auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
        if (slot < 6u)
            eq += slot * 16u;
        eq[0x0c] = 1;
    }

    botw::abi::call<void>(0x02d8173cu, detail::ptrOf(mActor));
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        botw::GuestLocal<be<u32>> flag(1u);
        botw::abi::call<void>(0x0344a898u, body, flag.ptr());
    }
}

void PlayerClimbRest::loadParams_() { getStaticParam(&mEnergyClimb_s, "EnergyClimb"); }

bool PlayerClimbRest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe7cu, 0x10490ef0u, 0x101c9904u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c98f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c98b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c98a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9894u>>(type);
}

bool PlayerClimbRest::isChangeable() const { return false; }

bool PlayerClimbRest::handleMessage_(const ksys::Message& message) {
    u32 res_1 = detail::vcallAt<u32>(&message, 0x0, 0x24, &message);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    return (((val_2 ^ 0x7800005u) == 0 ? 1u : 0u)) != 0;
}

BOTW_EXPORT(0x02c69664, &PlayerClimbRest::leave_);
BOTW_EXPORT(0x02c69910, &PlayerClimbRest::handleMessage_);
BOTW_EXPORT(0x02c698d0, &PlayerClimbRest::loadParams_);

BOTW_EXPORT(0x02c69c14, &PlayerClimbRest::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c69db0, &PlayerClimbRest::isChangeable);

} // namespace uking::action
