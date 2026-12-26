// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideChargeAttack.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

HorseRideChargeAttack* HorseRideChargeAttack::construct(HorseRideChargeAttack* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<HorseRideChargeAttack*>(detail::allocObject(0x68u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10110bbcu);
    for (s32 off = 0x20; off <= 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeField<u32>(self, 0x54, 0x10110ad4u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x34));
    detail::writeField<u32>(self, 0x40, 0xffffffffu);
    detail::writeField<u32>(self, 0x44, 0xffffffffu);
    detail::writeField<u32>(self, 0x48, 0u);
    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u8>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x54, 0x10110af4u);

    detail::writeField<u8>(self, 0x58, 0u);
    const f32 init_val = detail::readGlobal<f32>(0x10110b14u);
    detail::writeField<f32>(self, 0x5c, init_val);
    detail::writeField<f32>(self, 0x60, init_val);
    detail::writeField<f32>(self, 0x64, init_val);
    return self;
}

void HorseRideChargeAttack::loadParams_() {
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackableAngle_s, "AttackableAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseRideChargeAttack::init_(sead::Heap* heap) { return true; }

void HorseRideChargeAttack::leave_() {}

bool HorseRideChargeAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5f8u, 0x1048c5f4u, 0x10110ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110aa4u>>(type);
}

bool HorseRideChargeAttack::handleMessage_(const ksys::Message* message) {
    constexpr u32 kChargeAttackHit = 0x03800022u;
    if (actor::getMessageType(message) != kChargeAttackHit)
        return false;
    mIsHit = 1;
    mHitTarget = *detail::vcallAt<const HitTarget*>(message, 0x00, 0x14);
    return true;
}

BOTW_EXPORT(0x026c0fd4, &HorseRideChargeAttack::construct);
BOTW_EXPORT(0x026c19ec, &HorseRideChargeAttack::loadParams_);

BOTW_EXPORT(0x026c11c4, &HorseRideChargeAttack::init_);
BOTW_EXPORT(0x026c19e8, &HorseRideChargeAttack::leave_);
BOTW_EXPORT(0x026c21f4, &HorseRideChargeAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026c1bd0, &HorseRideChargeAttack::handleMessage_);

} // namespace uking::ai
