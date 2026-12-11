// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkNoWeaponAttackBase::init_(sead::Heap* heap) { return true; }

void ForkNoWeaponAttackBase::leave_() {}

bool ForkNoWeaponAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10057198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10057188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057168u>>(type);
}

namespace {

struct FixedString64 {
    gptr<char> mStringTop{};
    gptr<const void> mVtable{};
    be<s32> mBufferSize{};
    char mBuffer[64]{};
};
BOTW_CHECK_SIZE(FixedString64, 0x4c);
BOTW_CHECK_OFFSET(FixedString64, mBufferSize, 0x08);
BOTW_CHECK_OFFSET(FixedString64, mBuffer, 0x0c);

} // namespace

void ForkNoWeaponAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021f5eccu, this);
    mFlags.set(Flag_Changeable);
}

void ForkNoWeaponAttackBase::loadParams_() {
    botw::abi::call<void>(0x021f5edcu, this);
    getStaticParam(&mIsImpulseLarge_s, "IsImpulseLarge");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mAttackPowerScale_s, "AttackPowerScale");
    getStaticParam(&mIsUseAttackParam_s, "IsUseAttackParam");
    botw::GuestLocal<FixedString64> key_buf{};
    key_buf->mStringTop = key_buf->mBuffer;
    key_buf->mVtable = nullptr;
    key_buf->mBufferSize = 64;
    key_buf->mBuffer[0] = '\0';
    botw::GuestCString fmt("AtkBodyName%d");
    for (s32 i = 0; i < 3; ++i) {
        botw::abi::call<s32>(0x030b1cd4u, key_buf.ptr(), fmt.cstr(), i + 1);
        botw::GuestLocal<sead::SafeString> key(detail::ptrOf(key_buf->mStringTop));
        botw::abi::call<bool>(kGetStaticParamString, this, &mAtkBodyName_s[i], key.ptr());
    }
    getStaticParam(&mChmName1_s, "ChmName1");
}

BOTW_EXPORT(0x02217774, &ForkNoWeaponAttackBase::enter_);
BOTW_EXPORT(0x0221776c, &ForkNoWeaponAttackBase::init_);
BOTW_EXPORT(0x022177b0, &ForkNoWeaponAttackBase::leave_);
BOTW_EXPORT(0x022177b4, &ForkNoWeaponAttackBase::loadParams_);
BOTW_EXPORT(0x02217fd8, &ForkNoWeaponAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
