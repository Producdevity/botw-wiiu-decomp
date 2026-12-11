// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonThrowActorRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>

namespace uking::ai {

namespace {

struct GanonThrowSubObjView {
    BOTW_PAD(0x0, 0x16);
    be<u16> mState16;
};
BOTW_CHECK_OFFSET(GanonThrowSubObjView, mState16, 0x16);

struct GanonThrowActorView {
    BOTW_PAD(0x00, 0x390);
    gptr<GanonThrowSubObjView> mSub390;
    BOTW_PAD(0x394, 0x85c);
    u8 mPartsMgr[0x04]{};
    BOTW_PAD(0xbf4, 0x2d4);
    be<u16> mFlagsEC8;
};
BOTW_CHECK_OFFSET(GanonThrowActorView, mSub390, 0x390);
BOTW_CHECK_OFFSET(GanonThrowActorView, mPartsMgr, 0xbf0);
BOTW_CHECK_OFFSET(GanonThrowActorView, mFlagsEC8, 0xec8);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

} // namespace

void GanonThrowActorRoot::leave_() {
    auto* actor = reinterpret_cast<GanonThrowActorView*>(rawPtr(mActor));
    if (readRawBool(mIsWaitBulletDelete_s) != 0u ||
        static_cast<u16>(actor->mSub390->mState16) == 0u) {
        using GanonType = sead::RuntimeTypeInfo::TypeNode<0x10488f34u, 0x10488f38u, 0x100ff070u>;
        if (auto* ganon =
                reinterpret_cast<GanonThrowActorView*>(dynamicCast<GanonType>(actor, 0xe8u));
            ganon != nullptr && (static_cast<u16>(ganon->mFlagsEC8) & 0x200u) == 0u) {
            vcallSelf<void, 0x134u>(this);
        }
        if (readRawBool(mIsSendDeleteMessageAtLeave_s) != 0u)
            vcallSelf<void, 0x134u>(this);
        actor = reinterpret_cast<GanonThrowActorView*>(rawPtr(mActor));
    }
    botw::abi::call<void>(0x0294c588u, actor);
}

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
BOTW_EXPORT(0x026484a8, &GanonThrowActorRoot::leave_);
BOTW_EXPORT(0x026485a4, &GanonThrowActorRoot::loadParams_);

BOTW_EXPORT(0x026496ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02649734, &GanonThrowActorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
