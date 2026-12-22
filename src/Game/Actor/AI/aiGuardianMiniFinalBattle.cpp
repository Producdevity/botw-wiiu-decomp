// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniFinalBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GuardianMiniFinalBattle* GuardianMiniFinalBattle::construct(GuardianMiniFinalBattle* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = static_cast<GuardianMiniFinalBattle*>(detail::allocObject(0xacu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10109c40u);

    for (s32 off = 0x4c; off <= 0x64; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x10109a7cu);
    detail::writeField<u32>(self, 0x68, f_val);
    detail::writeField<u32>(self, 0x70, f_val);
    detail::writeField<u32>(self, 0x6c, f_val);
    detail::writeField<u8>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x74, 0u);

    const u32 self_addr = detail::guestAddrOf(self);
    for (s32 off = 0x7c; off <= 0x88; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x8c, 0x10109a44u);
    detail::writeField<u32>(self, 0x90, self_addr);
    detail::writeGuestPtr(self, 0x8c, 0x10109da0u);

    for (s32 off = 0x94; off <= 0xa0; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0xa4, 0x10109a44u);
    detail::writeField<u32>(self, 0xa8, self_addr);
    detail::writeGuestPtr(self, 0xa4, 0x10109dc8u);
    return self;
}

void helperStack_GuardianMiniChangeWeapon_0268a3b8(void* self);

void GuardianMiniFinalBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x0268a1a0u, this) != 0u) {
        botw::abi::call<void>(0x0268a1acu, this);
    } else {
        helperStack_GuardianMiniChangeWeapon_0268a3b8(this);
    }
}

void GuardianMiniFinalBattle::leave_() {
    botw::abi::call<void>(0x0268ab78u, this);
    botw::abi::call<void>(0x0268ab88u, this);
    botw::abi::call<void>(0x02596e60u, this);
}

void GuardianMiniFinalBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mAttackHitNum_s, "AttackHitNum");
    getStaticParam(&mIsPreAttackMove_s, "IsPreAttackMove");
    getStaticParam(&mRotNeckRate_s, "RotNeckRate");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

bool GuardianMiniFinalBattle::handleMessage_(const ksys::Message& msg) {
    if (static_cast<u32>(*virtualCall<const be<u32>*>(&msg, 0x00u, 3)) == 0x08000043u)
        fieldAt<be<s32>>(this, 0x74) = static_cast<s32>(fieldAt<be<s32>>(this, 0x74)) + 1;
    return false;
}

bool GuardianMiniFinalBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4a4u, 0x1048c4a8u, 0x10109a6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10109a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109a24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109a14u>>(type);
}

bool GuardianMiniFinalBattle::isChangeable() const { return false; }

BOTW_EXPORT(0x02689f3c, &GuardianMiniFinalBattle::construct);
BOTW_EXPORT(0x0268a47c, &GuardianMiniFinalBattle::enter_);
BOTW_EXPORT(0x0268ab98, &GuardianMiniFinalBattle::leave_);
BOTW_EXPORT(0x0268abd4, &GuardianMiniFinalBattle::loadParams_);
BOTW_EXPORT(0x0268ad74, &GuardianMiniFinalBattle::handleMessage_);

BOTW_EXPORT(0x0268b38c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268b414, &GuardianMiniFinalBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0268b510, &GuardianMiniFinalBattle::isChangeable);

} // namespace uking::ai
