// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTreasureBox.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct BodyCheckResult {
    be<u32> w0{};
    be<u32> w4{};
    be<u32> w8{};
};

bool isRigidBodyInState(void* actor) {
    void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xF4u));
    if (!phys)
        return false;
    if (botw::abi::call<bool>(0x0348609cu, phys))
        return false;
    void* body = rawPtr(fieldAt<gptr<void>>(phys, 0x64u));
    if (!botw::abi::call<bool>(0x03485be0u, phys))
        return false;
    if (!body)
        return false;
    const u32 count = fieldAt<be<u32>>(body, 0x08u);
    if (count == 0u)
        return true;
    botw::GuestLocal<BodyCheckResult> out;
    botw::abi::call<void>(0x034cefacu, out.ptr(), static_cast<u8*>(body) + 0x34u, count);
    return out->w0 == out->w8;
}

} // namespace

bool TreasureBox::handleMessage_(const ksys::Message& message) {
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1016b8e8u>("クローズ待機")))
        return false;

    void* actor = rawPtr(mActor);
    if (botw::abi::call<bool>(0x02b62c58u, actor))
        return true;

    if (isRigidBodyInState(actor))
        return true;

    return botw::abi::call<bool>(0x02b3637cu, static_cast<u8*>(static_cast<void*>(this)) + 0x44u,
                                 &message);
}

void TreasureBox::loadParams_() {
    getMapUnitParam(&mSharpWeaponJudgeType_m, "SharpWeaponJudgeType");
    getMapUnitParam(&mDropActor_m, "DropActor");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mIsSetupDropActor_a, "IsSetupDropActor");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
    getAITreeVariable(&mSharpWeaponAddParam_a, "SharpWeaponAddParam");
}

void TreasureBox::leave_() {}

bool TreasureBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0a8u, 0x1048e0acu, 0x1016b564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016b554u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016b544u>>(type);
}

BOTW_EXPORT(0x0293d0ac, &TreasureBox::leave_);
BOTW_EXPORT(0x0293d0b0, &TreasureBox::loadParams_);
BOTW_EXPORT(0x0293d1c4, &TreasureBox::handleMessage_);
BOTW_EXPORT(0x0293dd5c, &TreasureBox::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
