// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAttackJumpToTarget.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void AttackJumpToTarget::destroy(AttackJumpToTarget* self, u32 flags) {
    if (!self)
        return;
    if (void* sub = detail::addOffset(self, 0xa4)) {
        void* owner = detail::readPtr(self, 0xac);
        detail::writeField<u32>(self, 0xb4, 0x1001e9f0u);
        if (owner)
            detail::vcallAt<void>(owner, 0x1c, 0x64, sub);
    }
    botw::abi::call<void>(0x022c0058u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void AttackJumpToTarget::loadParams_() {
    botw::abi::call<void>(0x022c00bcu, this); // uking::action::JumpToTarget::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getStaticParam(&mPosOffsetDist_s, "PosOffsetDist");
    getStaticParam(&mIsCheckNoChangeAS_s, "IsCheckNoChangeAS");
}

bool AttackJumpToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048776cu, 0x10487768u, 0x1001ea18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487764u, 0x10487760u, 0x1001e9e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048775cu, 0x10487758u, 0x1001e9d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e9c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e9b0u>>(type);
}

BOTW_EXPORT(0x020f2f9c, &AttackJumpToTarget::destroy);
BOTW_EXPORT(0x020f346c, &AttackJumpToTarget::loadParams_);

BOTW_EXPORT(0x020f36e0, &AttackJumpToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
