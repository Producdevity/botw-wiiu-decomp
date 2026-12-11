// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWeaponThrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PlayerWeaponThrowActorView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x1200);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
};
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mSpeed1ae8, 0x1ae8);

} // namespace

void PlayerWeaponThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* p0 = reinterpret_cast<PlayerWeaponThrowActorView*>(detail::ptrOf(mActor));
    const u32 bit2 = (static_cast<u32>(p0->mFlags8dc) >> 2) & 1u;
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerWeaponThrowActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 1u;
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x40000000u;
    if (bit2 != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101dda44u), 1u, -1.0f);
        p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 4u;
        p->mSpeed1ae8 = 0.0f;
        p->mSpeed1ae4 = 0.0f;
        return;
    }
    if (botw::abi::call<u32>(0x02d82148u, p) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101dda44u), 1u, -1.0f);
        p->mSpeed1ae4 = 0.0f;
        p->mSpeed1ae8 = 0.0f;
        return;
    }
    botw::abi::call<void>(0x02d4b14cu, p, detail::globalPtr(0x101dda44u), 0u, -1.0f);
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 2u;
}

void PlayerWeaponThrow::loadParams_() {
    getStaticParam(&mThrowSpeedY_s, "ThrowSpeedY");
    getStaticParam(&mThrowSpeedF_s, "ThrowSpeedF");
    getStaticParam(&mSquatThrowSpeedF_s, "SquatThrowSpeedF");
}

bool PlayerWeaponThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d4u, 0x10491178u, 0x101dda2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dda1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd9bcu>>(type);
}

bool PlayerWeaponThrow::isChangeable() const { return false; }

BOTW_EXPORT(0x02cfa54c, &PlayerWeaponThrow::enter_);
BOTW_EXPORT(0x02cfb304, &PlayerWeaponThrow::loadParams_);

BOTW_EXPORT(0x02cfb68c, &PlayerWeaponThrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfb7cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cfb820, &PlayerWeaponThrow::isChangeable);

} // namespace uking::action
