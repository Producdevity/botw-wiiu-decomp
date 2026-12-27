// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerForkDropWeaponWithSpeed.h"

#include <new>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

PlayerForkDropWeaponWithSpeed*
PlayerForkDropWeaponWithSpeed::construct(PlayerForkDropWeaponWithSpeed* self,
                                         const ksys::act::ai::ActionBase::InitArg& arg) {
    if (!self) {
        self = botw::abi::call<PlayerForkDropWeaponWithSpeed*>(kOperatorNew,
                                                               static_cast<u32>(sizeof(*self)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x021fcd60u, self, &arg);
    self->mDropActive = 0u;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x101ced98u);
    botw::GuestLocal<sead::SafeString> init_str(sead::SafeString::fromGuestAddr(0x101ced6cu));
    new (&self->mWeaponName) sead::FixedSafeString<0x40>(sead::SafeString::NoInitTag{});
    self->mWeaponName.mStringTop = self->mWeaponName.mBuffer;
    self->mWeaponName.mBufferSize = 0x40;
    self->mWeaponName.mVtable = gptr<const void>::from_raw(0x10263950u);
    self->mWeaponName.assureTerminationImpl_();
    self->mWeaponName.mVtable = gptr<const void>::from_raw(0x101ceca4u);
    self->mWeaponName.assignCopy(*init_str);
    self->mWeaponName.mVtable = gptr<const void>::from_raw(0x101cecd4u);
#else
    new (&self->mWeaponName) sead::FixedSafeString<0x40>(sead::SafeString(""), 0u);
#endif
    return self;
}

void PlayerForkDropWeaponWithSpeed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021fd338u, this);

    auto* player =
        dynamicCastActor<void, 0x10486330u, 0x10486334u, 0x101ced3cu>(detail::ptrOf(mActor));
    if (!player)
        return;

    const u32 slot = detail::readField<u32>(detail::readPtr(this, 0x10), 0x0);
    auto* equip_arr = detail::vcallAt<u8*>(player, 0xe8, 0x314);
    if (slot < 6u)
        equip_arr += slot * 0x10u;

    const u32 has_weapon = botw::abi::call<u32>(0x0378da88u, equip_arr);
    mDropActive = static_cast<u8>(has_weapon);
    if (has_weapon == 0u) {
        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x101ced6du));
        mWeaponName.assignCopy(*empty_str);
        return;
    }

    const u32 slot2 = detail::readField<u32>(detail::readPtr(this, 0x10), 0x0);
    void* equip_mgr = detail::vcallAt<void*>(player, 0xe8, 0x314);
    auto* weapon = botw::abi::call<ksys::act::Actor*>(0x033bccd8u, equip_mgr, slot2);
    if (auto* weapon_actor =
            dynamicCastActor<ksys::act::BaseProc, 0x10486440u, 0x104864a4u, 0x101ced2cu>(weapon)) {
        mWeaponName.assignCopy(weapon_actor->mName);
    } else {
        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x101ced6du));
        mWeaponName.assignCopy(*empty_str);
    }
}

void PlayerForkDropWeaponWithSpeed::calc_() {
    if (mDropActive == 0u)
        return;

    auto* player =
        dynamicCastActor<void, 0x10486330u, 0x10486334u, 0x101ced3cu>(detail::ptrOf(mActor));
    if (!player) {
        botw::abi::call<void>(0x030734d8u, 0x11u);
        botw::abi::call<void>(0x021fce18u, this);
        return;
    }

    if (auto* player2 = dynamicCastActor<void, 0x10487008u, 0x10487214u, 0x101ced5cu>(
            static_cast<ksys::act::Actor*>(player))) {
        if (botw::abi::call<s32>(0x02d90580u, player2) > 2)
            return;
        if (((detail::readField<u32>(player2, 0x8e0) >> 8) & 1u) != 0u)
            return;

        const u32 slot = detail::readField<u32>(detail::readPtr(this, 0x10), 0x0);
        void* equip_mgr = detail::vcallAt<void*>(player2, 0xe8, 0x314);
        auto* weapon = botw::abi::call<ksys::act::Actor*>(0x033bccd8u, equip_mgr, slot);
        if (auto* weapon_actor =
                dynamicCastActor<void, 0x10486440u, 0x104864a4u, 0x101ced2cu>(weapon)) {
            void* sub = detail::readPtr(detail::readPtr(weapon_actor, 0x39c), 0x68);
            if (botw::abi::call<u32>(0x0371afc0u, sub, detail::globalPtr(0x101ced70u)) != 0u)
                return;
        }

        if (((detail::readField<u32>(player2, 0x8e0) >> 0x17) & 1u) != 0u) {
            const u32 slot_a = botw::abi::call<u32>(0x02d95b74u, player2);
            const u32 slot_b = detail::readField<u32>(detail::readPtr(this, 0x10), 0x0);
            if (slot_a != slot_b) {
                auto* equip_arr = detail::vcallAt<u8*>(player2, 0xe8, 0x314);
                if (slot_b < 6u)
                    equip_arr += slot_b * 0x10u;
                if (detail::readField<u8>(equip_arr, 0x0c) != 0u)
                    return;
            }
        } else {
            const u32 slot_b = detail::readField<u32>(detail::readPtr(this, 0x10), 0x0);
            auto* equip_arr = detail::vcallAt<u8*>(player2, 0xe8, 0x314);
            if (slot_b < 6u)
                equip_arr += slot_b * 0x10u;
            if (detail::readField<u8>(equip_arr, 0x0c) != 0u)
                return;
        }
    }

    botw::abi::call<void>(0x030734d8u, 0x11u);
    botw::abi::call<void>(0x021fce18u, this);

    const u32 slot_c = detail::readField<u32>(detail::readPtr(this, 0x10), 0x0);
    auto* equip_arr = detail::vcallAt<u8*>(player, 0xe8, 0x314);
    if (slot_c < 6u)
        equip_arr += slot_c * 0x10u;
    if (botw::abi::call<u32>(0x0378da88u, equip_arr) == 0u) {
        mDropActive = 0u;
        botw::abi::call<void>(0x03073184u, 10u, &mWeaponName);
    }
}

bool PlayerForkDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff04u, 0x10490fa4u, 0x101cec94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a3cu, 0x10488a40u, 0x101cec84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a34u, 0x10488a38u, 0x101cec74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cec64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cec54u>>(type);
}

bool PlayerForkDropWeaponWithSpeed::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021fd330u, this, heap);
}
void PlayerForkDropWeaponWithSpeed::leave_() { botw::abi::tail_call<void>(0x021fd34cu, this); }
void PlayerForkDropWeaponWithSpeed::loadParams_() { botw::abi::tail_call<void>(0x021fd350u, this); }

BOTW_EXPORT(0x02c8dbac, &PlayerForkDropWeaponWithSpeed::construct);
BOTW_EXPORT(0x02c8ddc0, &PlayerForkDropWeaponWithSpeed::init_);
BOTW_EXPORT(0x02c8ddc4, &PlayerForkDropWeaponWithSpeed::enter_);
BOTW_EXPORT(0x02c8e138, &PlayerForkDropWeaponWithSpeed::calc_);
BOTW_EXPORT(0x02c8e3f8, &PlayerForkDropWeaponWithSpeed::leave_);
BOTW_EXPORT(0x02c8e3fc, &PlayerForkDropWeaponWithSpeed::loadParams_);
BOTW_EXPORT(0x02c8dd6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fcdc4u>);
BOTW_EXPORT(0x02c8e6f0, &PlayerForkDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
