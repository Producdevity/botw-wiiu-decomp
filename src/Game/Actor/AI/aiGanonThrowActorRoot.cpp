// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonThrowActorRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct GanonThrowActorView {
    BOTW_PAD(0x00, 0xbf0);
    u8 mPartsMgr[0x04]{};
};
BOTW_CHECK_OFFSET(GanonThrowActorView, mPartsMgr, 0xbf0);

} // namespace

bool GanonThrowActorRoot::init_(sead::Heap* heap) {
    using GanonActorType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ff060u>;
    auto* ganon =
        reinterpret_cast<GanonThrowActorView*>(dynamicCast<GanonActorType>(rawPtr(mActor), 0xe8u));
    if (!ganon)
        return false;
    if (botw::abi::call<bool>(0x0294ba8cu))
        return true;

    botw::abi::call<void>(0x03126af4u, ganon->mPartsMgr, &mRegisterPartsName_s, heap);
    void* obj = botw::abi::call<void*>(0x0264772cu, this, 0u);
    if (!obj)
        return false;

    botw::abi::call<void>(0x03126e5cu, ganon->mPartsMgr, &mRegisterPartsName_s, obj);
    return true;
}

void GanonThrowActorRoot::loadParams_() {
    getStaticParam(&mAttackDamage_s, "AttackDamage");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAddAtackPower_s, "AddAtackPower");
    getStaticParam(&mIsThrowQuick_s, "IsThrowQuick");
    getStaticParam(&mIsWaitBulletDelete_s, "IsWaitBulletDelete");
    getStaticParam(&mIsSetSystemGroupHandler_s, "IsSetSystemGroupHandler");
    getStaticParam(&mIsSendDeleteMessageAtLeave_s, "IsSendDeleteMessageAtLeave");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getStaticParam(&mRegisterPartsName_s, "RegisterPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mViewPos_d, "ViewPos");
}

bool GanonThrowActorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c188u, 0x1048c18cu, 0x100ff010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ff000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100feff0u>>(type);
}

BOTW_EXPORT(0x02647c58, &GanonThrowActorRoot::init_);
BOTW_EXPORT(0x026485a4, &GanonThrowActorRoot::loadParams_);

BOTW_EXPORT(0x026496ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02649734, &GanonThrowActorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
