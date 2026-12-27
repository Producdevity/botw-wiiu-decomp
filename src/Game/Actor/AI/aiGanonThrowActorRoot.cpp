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

struct GanonThrowLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(GanonThrowLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(GanonThrowLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(GanonThrowLinkData, mFlag8, 0x8);

struct GanonThrowActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GanonThrowActorRefLocal, 0xc);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

} // namespace

void GanonThrowActorRoot::destroy(GanonThrowActorRoot* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100ff268u);
#endif

    using GanonActorType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ff060u>;
    using ChildActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ff020u>;

    auto* ganon = reinterpret_cast<GanonThrowActorView*>(
        dynamicCast<GanonActorType>(rawPtr(self->mActor), 0xe8u));
    if (ganon != nullptr) {
        botw::GuestLocal<GanonThrowActorRefLocal> ref;
        ref->mFlag0 = 0u;
        ref->mVal4 = 0u;
        ref->mFlag8 = 0u;

        auto* link = botw::abi::call<GanonThrowLinkData*>(0x031271f0u, ganon->mPartsMgr,
                                                          &self->mRegisterPartsName_s);
        if (static_cast<s32>(link->mIndex) != -1) {
            void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                  static_cast<s32>(link->mIndex), link->mFlag8);
            if (target != nullptr) {
                target = dynamicCast<ChildActorType>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(0x030bb69cu, mgr);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
        if (static_cast<u32>(ref->mVal4) != 0u)
            botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
        botw::abi::call<void>(0x03126cb0u, ganon->mPartsMgr, &self->mRegisterPartsName_s);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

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

void GanonThrowActorRoot::calc_() {
    auto* child = vcallGetCurrentChild();
    void* target_pos = rawPtr(mTargetPos_d);
    botw::GuestLocal<sead::SafeString> target_pos_key(sead::SafeString::fromGuestAddr(0x100ff144u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x0264925cu;
    child->setDynamicParamImpl<0x026495a0u>(target_pos, target_pos_key.ptr(), setter_pmf.ptr());
    botw::abi::call<void>(0x0294c4d4u, rawPtr(mActor), target_pos, 1u, 1u);

    botw::GuestLocal<sead::SafeString> state_wait(sead::SafeString::fromGuestAddr(0x100ff15cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, state_wait.ptr()) != 0u) {
        using GanonActorType =
            sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ff060u>;
        using ChildActorType =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ff020u>;

        auto* ganon = reinterpret_cast<GanonThrowActorView*>(
            dynamicCast<GanonActorType>(rawPtr(mActor), 0xe8u));
        if (ganon == nullptr)
            return;

        botw::GuestLocal<GanonThrowActorRefLocal> ref;
        ref->mFlag0 = 0u;
        ref->mVal4 = 0u;
        ref->mFlag8 = 0u;

        auto* link = botw::abi::call<GanonThrowLinkData*>(0x031271f0u, ganon->mPartsMgr,
                                                          &mRegisterPartsName_s);
        if (static_cast<s32>(link->mIndex) == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        } else {
            void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                  static_cast<s32>(link->mIndex), link->mFlag8);
            if (target != nullptr) {
                target = dynamicCast<ChildActorType>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(0x030bb69cu, mgr);
        }

        if (static_cast<u32>(ref->mVal4) == 0u ||
            botw::abi::call<u32>(0x030e0f04u, ref.ptr()) == 0u) {
            setFailed();
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
            return;
        }

        if (readRawBool(mIsThrowQuick_s) != 0u) {
            vcallSelf<void, 0x124u>(this);
        } else {
            botw::abi::call<void>(0x02647d80u, this);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        return;
    }

    botw::GuestLocal<sead::SafeString> state_prepare(sead::SafeString::fromGuestAddr(0x100ff12cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, state_prepare.ptr()) != 0u) {
        auto* cur_child = vcallGetCurrentChild();
        if (aiIsChildFinished(cur_child) || aiIsChildFailed(cur_child))
            vcallSelf<void, 0x124u>(this);
        return;
    }

    botw::GuestLocal<sead::SafeString> state_throw(sead::SafeString::fromGuestAddr(0x100ff150u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, state_throw.ptr()) != 0u) {
        auto* cur_child = vcallGetCurrentChild();
        if (!aiIsChildFinished(cur_child) && !aiIsChildFailed(cur_child))
            return;
        mFlag54 = 1u;
        if (readRawBool(mIsWaitBulletDelete_s) != 0u) {
            botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x100ff134u>(""), 0u);
            return;
        }
        setFinished();
        return;
    }

    botw::GuestLocal<sead::SafeString> state_delete_wait(
        sead::SafeString::fromGuestAddr(0x100ff134u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, state_delete_wait.ptr()) != 0u) {
        if (vcallSelf<u32, 0x11cu>(this) != 0u)
            setFinished();
    }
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

BOTW_EXPORT(0x02647460, &GanonThrowActorRoot::destroy);
BOTW_EXPORT(0x02647c58, &GanonThrowActorRoot::init_);
BOTW_EXPORT(0x02647fd8, &GanonThrowActorRoot::calc_);
BOTW_EXPORT(0x026484a8, &GanonThrowActorRoot::leave_);
BOTW_EXPORT(0x026485a4, &GanonThrowActorRoot::loadParams_);

BOTW_EXPORT(0x026496ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02649734, &GanonThrowActorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
