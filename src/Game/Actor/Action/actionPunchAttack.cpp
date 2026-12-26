// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPunchAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PunchAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489118u, 0x1048911cu, 0x10090700u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100906c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100906b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100906a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090688u>>(type);
}

void PunchAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02345624u, this);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x54));
    detail::vcallAt<void>(detail::fieldPtr(this, 0x34), 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x34);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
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

void PunchAttack::leave_() {
    botw::abi::call<void>(0x02367ebcu, this);
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x54));
    botw::abi::call<void>(0x023fec98u, this);
}

void PunchAttack::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
    getStaticParam(&mIsIniviciblePierce_s, "IsIniviciblePierce");
    getStaticParam(&mIsImpulseLarge_s, "IsImpulseLarge");
    getStaticParam(&mIsHeavy_s, "IsHeavy");
    getStaticParam(&mIsHammer_s, "IsHammer");
    getStaticParam(&mASName_s, "ASName");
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
}

bool PunchAttack::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02367be8, &PunchAttack::enter_);
BOTW_EXPORT(0x02367fdc, &PunchAttack::leave_);
BOTW_EXPORT(0x0236801c, &PunchAttack::loadParams_);
BOTW_EXPORT(0x02368510, &PunchAttack::isFinished);
BOTW_EXPORT(0x02368560, &PunchAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
