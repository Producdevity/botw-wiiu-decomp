// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInsectRoot.h"
#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"

#include <cstring>
#include <limits>

namespace uking::ai {

namespace {

struct InsectSub388View {
    BOTW_PAD(0x0, 0x48);
    be<u32> mFlags48;
    be<s32> mCounter4C;
};
BOTW_CHECK_OFFSET(InsectSub388View, mFlags48, 0x48);
BOTW_CHECK_OFFSET(InsectSub388View, mCounter4C, 0x4c);

struct InsectActorView {
    BOTW_PAD(0x0, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0xc);
    be<f32> mPosZ;
    BOTW_PAD(0x228, 0x160);
    gptr<InsectSub388View> mSub388;
    BOTW_PAD(0x38c, 0xab);
    u8 mInWater437;
};
BOTW_CHECK_OFFSET(InsectActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(InsectActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(InsectActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(InsectActorView, mSub388, 0x388);
BOTW_CHECK_OFFSET(InsectActorView, mInWater437, 0x437);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

f32 quietCopyF32(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

} // namespace

void InsectRoot::calc_() {
    auto* actor = reinterpret_cast<InsectActorView*>(rawPtr(mActor));
    InsectSub388View* sub = actor->mSub388;
    const u32 flags = static_cast<u32>(sub->mFlags48);
    if (static_cast<s32>(sub->mCounter4C) <= 0)
        sub->mCounter4C = 1;
    sub->mFlags48 = flags | 0x1u;

    if (botw::abi::call<s32>(0x02b052b4u, rawPtr(mActor)) == 0) {
        actor = reinterpret_cast<InsectActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = quietCopyF32(static_cast<f32>(actor->mPosX));
        pos->y = quietCopyF32(static_cast<f32>(actor->mPosY));
        pos->z = quietCopyF32(static_cast<f32>(actor->mPosZ));
        void* worldMgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
        const s32 a = botw::abi::call<s32>(0x03677250u, worldMgr, pos.ptr());
        const s32 b = botw::abi::call<s32>(0x026d4418u, this);
        if (a > b) {
            bool isEscaping = false;
            {
                botw::GuestLocal<sead::SafeString> k1(sead::SafeString::fromGuestAddr(0x10113ea0u));
                if (botw::abi::call<s32>(0x037b82e8u, this, k1.ptr()) != 0) {
                    isEscaping = true;
                } else {
                    botw::GuestLocal<sead::SafeString> k2(
                        sead::SafeString::fromGuestAddr(0x10113ea8u));
                    if (botw::abi::call<s32>(0x037b82e8u, this, k2.ptr()) != 0)
                        isEscaping = true;
                }
            }
            if (isEscaping) {
                botw::abi::call<void>(0x037924b4u, &mDespawnTimer);
                if (!(static_cast<f32>(mDespawnTimer) > std::numeric_limits<f32>::epsilon())) {
                    botw::abi::call<void>(0x03797a04u, rawPtr(mActor), 1, 0, 0);
                    return;
                }
                botw::abi::call<void>(0x025348c4u, this);
                return;
            }
            mTimerA8 = 20.0f;
            mTimerAC = -1.0f;
            mDespawnTimer = 20.0f;
            botw::abi::call<void>(0x026d4450u, this);
            return;
        }
    }

    actor = reinterpret_cast<InsectActorView*>(rawPtr(mActor));
    if (actor->mInWater437 != 0u && readRawBool(mIsEscapeInWater_s) != 0u) {
        bool notEscaping = true;
        {
            botw::GuestLocal<sead::SafeString> k1(sead::SafeString::fromGuestAddr(0x10113ea0u));
            if (botw::abi::call<s32>(0x037b82e8u, this, k1.ptr()) != 0) {
                notEscaping = false;
            } else {
                botw::GuestLocal<sead::SafeString> k2(sead::SafeString::fromGuestAddr(0x10113ea8u));
                if (botw::abi::call<s32>(0x037b82e8u, this, k2.ptr()) != 0)
                    notEscaping = false;
            }
        }
        if (notEscaping) {
            botw::abi::call<void>(0x026d4450u, this);
            return;
        }
    } else if (vcallSelf<s32, 0x34u>(this) != 0) {
        auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
        if (vcallSelf<s32, 0x24u>(child) != 0) {
            botw::abi::call<void>(0x026d4450u, this);
            return;
        }
    }

    botw::abi::call<void>(0x025348c4u, this);
}

void InsectRoot::loadParams_() {
    botw::abi::call<void>(0x02534b3cu, this); // uking::ai::CapturedActorRoot::loadParams_
    getStaticParam(&mIsEscapeInWater_s, "IsEscapeInWater");
}

bool InsectRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x02534224u, this, heap); }

void InsectRoot::leave_() { botw::abi::call<void>(0x02534b38u, this); }

bool InsectRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5d0u, 0x1048b5d4u, 0x10113e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x10113e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113e60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113e50u>>(type);
}

bool InsectRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kMessageEscape = 0x03000009u;
    constexpr u32 kDead = 0x10113eb4u;
    constexpr u32 kEscape = 0x10113ebcu;
    constexpr f32 kUnlimited = 1000000.0f;
    if (actor::getMessageType(message) != kMessageEscape || mIsEscaping != 0u ||
        isCurrentChild(*this, kDead)) {
        return false;
    }
    if (isCurrentChild(*this, kEscape))
        botw::abi::call<void>(0x0253564cu, this);
    mEscapeDistance = kUnlimited;
    mEscapeTimer = -1.0f;
    mIsEscaping = 1;
    mEscapeTime = kUnlimited;
    return true;
}

BOTW_EXPORT(0x026d48a8, &InsectRoot::loadParams_);

BOTW_EXPORT(0x026d4388, &InsectRoot::init_);
BOTW_EXPORT(0x026d4508, &InsectRoot::calc_);
BOTW_EXPORT(0x026d4784, &InsectRoot::leave_);
BOTW_EXPORT(0x026d4b3c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d4b8c, &InsectRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d4c88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d4788, &InsectRoot::handleMessage_);

} // namespace uking::ai
