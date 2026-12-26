// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedDeadlyBlowWeapon.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

constexpr actor::RuntimeType kWeaponType{0x10486440u, 0x104864a4u, 0x1000d540u};

} // namespace

namespace {

struct DeadlyBlowEffectView {
    BOTW_PAD(0x00, 0x10);
    be<u8> mFlags{};
};
BOTW_CHECK_OFFSET(DeadlyBlowEffectView, mFlags, 0x10);

struct DeadlyBlowActorView {
    BOTW_PAD(0x00, 0x874);
    be<s32> mEquipState{};
    BOTW_PAD(0x878, 0x28);
    be<u8> mIsActive{};
    BOTW_PAD(0x8a1, 0xcf);
    gptr<DeadlyBlowEffectView> mEffect{};
};
BOTW_CHECK_OFFSET(DeadlyBlowActorView, mEquipState, 0x874);
BOTW_CHECK_OFFSET(DeadlyBlowActorView, mIsActive, 0x8a0);
BOTW_CHECK_OFFSET(DeadlyBlowActorView, mEffect, 0x970);

} // namespace

void EquipedDeadlyBlowWeapon::calc_() {
    botw::abi::call<void>(0x032679b8u, this);
    auto* actor = dynamicCastActor<DeadlyBlowActorView, 0x10486440u, 0x104864a4u, 0x1000d540u>(
        detail::ptrOf(mActor));
    if (!actor) {
        return;
    }
    if (detail::vcallAt<u32>(actor, 0xe8, 0x4ec) == 0) {
        return;
    }
    if (static_cast<u8>(actor->mIsActive) == 0) {
        return;
    }
    const s32 state = actor->mEquipState;
    if (state != 0 && state != 2) {
        return;
    }
    if (detail::vcallAt<u32>(actor, 0xe8, 0x6b4) == 0) {
        auto* eff = detail::ptrOf(actor->mEffect);
        if (!eff || (static_cast<u8>(eff->mFlags) & 1u) == 0) {
            if (!eff) {
                return;
            }
            botw::abi::call<void>(0x024b3048u, eff);
        }
    }
    if (auto* eff = detail::ptrOf(actor->mEffect)) {
        eff->mFlags = static_cast<u8>(eff->mFlags) | 4u;
    }
}

bool EquipedDeadlyBlowWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f04u, 0x10486f08u, 0x1000d520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1000d510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d4e0u>>(type);
}

void EquipedDeadlyBlowWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03267784u, this, params);
}
void EquipedDeadlyBlowWeapon::leave_() { botw::abi::tail_call<void>(0x03267a58u, this); }
void EquipedDeadlyBlowWeapon::loadParams_() { botw::abi::tail_call<void>(0x03267a68u, this); }

bool EquipedDeadlyBlowWeapon::handleMessage_(const ksys::Message* message) {
    constexpr u32 kDeadlyBlowHit = 0x080000e0u;
    if (message == nullptr || detail::vcallAt<s32>(message, 0x00, 0x34) != -1 ||
        actor::getMessageType(message) != kDeadlyBlowHit) {
        return false;
    }
    auto* weapon = actor::dynamicCast<actor::ActorView, kWeaponType>(detail::ptrOf(mActor));
    if (weapon == nullptr)
        return false;
    if (auto* durability = detail::readPtr(weapon, 0x970))
        botw::abi::call<void>(0x024aa09cu, durability);
    return true;
}

BOTW_EXPORT(0x02077fcc, &EquipedDeadlyBlowWeapon::enter_);
BOTW_EXPORT(0x02077fd0, &EquipedDeadlyBlowWeapon::calc_);
BOTW_EXPORT(0x020780ec, &EquipedDeadlyBlowWeapon::leave_);
BOTW_EXPORT(0x020781f8, &EquipedDeadlyBlowWeapon::loadParams_);
BOTW_EXPORT(0x020784bc, &EquipedDeadlyBlowWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02077f04,
            &constructActionWithPad<EquipedDeadlyBlowWeapon, 0x1000d564u, 0x032676b0u, 0x10u>);
BOTW_EXPORT(0x020780f0, &EquipedDeadlyBlowWeapon::handleMessage_);

} // namespace uking::action
