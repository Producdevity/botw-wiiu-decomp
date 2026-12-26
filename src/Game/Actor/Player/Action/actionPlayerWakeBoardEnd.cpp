// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardEnd.h"
#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWakeBoardEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900acu, 0x10491150u, 0x101dc97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc96cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc94cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc93cu>>(type);
}

void PlayerWakeBoardEnd::calc_() { botw::abi::tail_call<void>(0x030ea2ccu, this); }

void PlayerWakeBoardEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kPlayerActionEnter = 0x02c64378u;
    botw::abi::call<void>(kPlayerActionEnter, this, params);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                          detail::globalPtr<const char>(0x101dc99cu), 1, -1.0f);
    auto* equipment = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    auto* shield = detail::readPtr(equipment, 0x70);
    if (shield != nullptr && (detail::readField<u16>(shield, 0x44) & 1u) != 0u) {
        botw::abi::call<void>(0x03364334u, shield);
        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0);
        botw::GuestLocal<sead::Vector3f> up(0.0f, 1.0f, 0.0f);
        botw::abi::call<void>(0x02d68cecu, detail::ptrOf(mActor), up.ptr(), 2.0f);
    }
    botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02cf3b88, &PlayerWakeBoardEnd::calc_);
BOTW_EXPORT(0x02cf3e50, &PlayerWakeBoardEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf3f90, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf3a68,
            &constructActionWithPad<PlayerWakeBoardEnd, 0x101dc9b0u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cf3acc, &PlayerWakeBoardEnd::enter_);

} // namespace uking::action
