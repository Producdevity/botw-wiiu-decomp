// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRiddenByNPC.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

#include <cmath>

namespace uking::ai {

namespace {

using HorseType = sead::RuntimeTypeInfo::TypeNode<0x1048688cu, 0x104868f0u, 0x101105d8u>;

struct HorseNpcNavView {
    BOTW_PAD(0x0, 0x194);
    u8 mVal194;
    BOTW_PAD(0x195, 0x3);
    u8 mLock198[0x3c];
    be<u32> mFlags1D4;
    BOTW_PAD(0x1d8, 0x8c);
    be<f32> mVal264;
};
BOTW_CHECK_OFFSET(HorseNpcNavView, mVal194, 0x194);
BOTW_CHECK_OFFSET(HorseNpcNavView, mLock198, 0x198);
BOTW_CHECK_OFFSET(HorseNpcNavView, mFlags1D4, 0x1d4);
BOTW_CHECK_OFFSET(HorseNpcNavView, mVal264, 0x264);

struct HorseRiderCtrlView {
    BOTW_PAD(0x0, 0x7c);
    gptr<be<f32>> mPtr7C;
    be<u32> mVal80;
};
BOTW_CHECK_OFFSET(HorseRiderCtrlView, mPtr7C, 0x7c);
BOTW_CHECK_OFFSET(HorseRiderCtrlView, mVal80, 0x80);

struct HorseLeaveCtrlView {
    BOTW_PAD(0x0, 0x8);
    u8 mSub08[0x4];
};
BOTW_CHECK_OFFSET(HorseLeaveCtrlView, mSub08, 0x8);

struct HorseElemView {
    BOTW_PAD(0x0, 0xf0);
    be<f32> mValF0;
};
BOTW_CHECK_OFFSET(HorseElemView, mValF0, 0xf0);

struct HorseHolderView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<HorseElemView>> mBuf;
};
BOTW_CHECK_OFFSET(HorseHolderView, mCount, 0x240);
BOTW_CHECK_OFFSET(HorseHolderView, mBuf, 0x244);

struct HorseSub39CView {
    BOTW_PAD(0x0, 0x78);
    gptr<HorseHolderView> mHolder;
};
BOTW_CHECK_OFFSET(HorseSub39CView, mHolder, 0x78);

struct HorseNpcActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<HorseSub39CView> mSub39C;
};
BOTW_CHECK_OFFSET(HorseNpcActorView, mSub39C, 0x39c);

void recordHorseSender(void* horse, const ksys::Message& message) {
    if (horse == nullptr)
        return;
    const auto* sender = static_cast<const be<u32>*>(msgSender(message));
    auto* dst = reinterpret_cast<be<u32>*>(static_cast<u8*>(horse) + 0x79cu);
    dst[0] = sender[0];
    dst[1] = sender[1];
    dst[2] = sender[2];
    dst[3] = sender[3];
}

void initHorseInlineParams(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0420cbd8u, params, 0x20u, 0x34u, 0x026c0600u);
    fieldAt<be<u32>>(params, 0x680u) = 0u;
}

void destroyHorseInlineParams(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0420cd64u, params, 0x20u, 0x34u, 0x026c069cu, 0u, 0u);
}

} // namespace

void HorseRiddenByNPC::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032c15c8u, this, params);

    auto& nan_guard = botw::global_at<be<u32>, 0x10485d38u>();
    if (static_cast<u32>(nan_guard) == 0u) {
        nan_guard = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const f32 nan_v = botw::global_at<be<f32>, 0x10486b1cu>();
    mFlag4C = 0u;
    mVal38 = 0.0f;
    mVal3C = 0.0f;
    mVec2C.x = nan_v;
    mVec2C.y = nan_v;
    mVec2C.z = nan_v;

    if (auto* nav = virtualCall<HorseNpcNavView*>(rawPtr(mActor), 0xe8u, 44u); nav != nullptr) {
        botw::abi::call<void>(0x03467648u, nav, 21u);
        nav->mFlags1D4 = static_cast<u32>(nav->mFlags1D4) | 0x02000000u;
    }

    mVal44 = 0.0f;
    if (void* horse = dynamicCast<HorseType>(rawPtr(mActor), 0xe8u); horse != nullptr) {
        if (botw::abi::call<u32>(0x032e5fd4u, horse) != 0u)
            mFlag4C = static_cast<u8>(mFlag4C | 0x20u);
        else
            mFlag4C = static_cast<u8>(mFlag4C & ~0x20u);
    }

    if (auto* rider_ctrl = virtualCall<HorseRiderCtrlView*>(rawPtr(mActor), 0xe8u, 131u);
        rider_ctrl != nullptr) {
        if (auto* sub39c = rawPtr(reinterpret_cast<HorseNpcActorView*>(rawPtr(mActor))->mSub39C);
            sub39c != nullptr) {
            if (auto* holder = rawPtr(sub39c->mHolder); holder != nullptr) {
                const auto* elem =
                    rawPtr(rawPtr(holder->mBuf)[static_cast<u32>(holder->mCount) > 47u ? 47u : 0u]);
                if (elem != nullptr) {
                    const f32 p = botw::abi::call<f32>(
                        0x0421067cu, 1.0f - static_cast<f32>(elem->mValF0), 0.6666666865348816f);
                    mVal40 = 1.0f - p;
                    rider_ctrl->mVal80 = 0x102ac300u;
                    rider_ctrl->mPtr7C = &mVal40;
                }
            }
        }
    }

    aiChangeChildRaw(this, rodataStr<0x10110614u>("待機"));
}

void HorseRiddenByNPC::leave_() {
    botw::abi::call<void>(0x032c18dcu, this);

    if (auto* ctrl = virtualCall<HorseLeaveCtrlView*>(rawPtr(mActor), 0xe8u, 130u);
        ctrl != nullptr) {
        botw::abi::call<void>(0x0330008cu, ctrl->mSub08);
        botw::abi::call<void>(0x032e1a1cu, ctrl);
    }

    if (auto* nav = virtualCall<HorseNpcNavView*>(rawPtr(mActor), 0xe8u, 44u); nav != nullptr) {
        botw::abi::call<void>(0x03467648u, nav, static_cast<u32>(nav->mVal194));
        const f32 v = mVal3C;
        if (v > 0.0f && v == v && std::fabs(v) <= 3.4028234663852886e+38f) {
            botw::abi::call<void>(0x030bb668u, nav->mLock198);
            nav->mVal264 = v;
            nav->mFlags1D4 = static_cast<u32>(nav->mFlags1D4) | 0x20u;
            botw::abi::call<void>(0x030bb69cu, nav->mLock198);
        }
        nav->mFlags1D4 = static_cast<u32>(nav->mFlags1D4) & ~0x02000000u;
    }

    if (void* horse = dynamicCast<HorseType>(rawPtr(mActor), 0xe8u); horse != nullptr)
        botw::abi::call<void>(0x032e5f88u, horse, (mFlag4C & 0x20u) != 0u ? 1u : 0u);
}

bool HorseRiddenByNPC::handleMessage_(const ksys::Message& message) {
    void* horse = dynamicCast<HorseType>(rawPtr(mActor), 0xe8u);
    const u32 type = msgType(message);

    switch (type) {
    case 0x0380000eu:
        if (horse != nullptr) {
            fieldAt<be<u32>>(horse, 0x794u) = virtualCall<u32>(&message, 0u, 4u);
            recordHorseSender(horse, message);
        }
        return true;

    case 0x03800008u:
    case 0x03800009u:
        if ((mFlag4C & 0x10u) == 0u) {
            void* data = msgData(message);
            botw::abi::call<void>(0x030bb668u, data);
            botw::GuestLocal<ksys::act::ai::InlineParamPack> params{};
            initHorseInlineParams(params.ptr());
            botw::GuestLocal<sead::SafeString> actor_key(
                botw::global_ptr_at<const char, 0x10110660u>());
            botw::abi::call<void>(0x030ec8d0u, params.ptr(), static_cast<u8*>(data) + 0x3cu,
                                  actor_key.ptr(), -1);
            botw::GuestLocal<sead::SafeString> speed_key(
                botw::global_ptr_at<const char, 0x101106c8u>());
            params->addFloat(static_cast<f32>(fieldAt<be<f32>>(data, 0x48u)), *speed_key, -1);
            const bool use_alt =
                aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x10110628u>()) ||
                aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x101106d8u>());
            aiChangeChildRaw(this,
                             use_alt ? botw::global_ptr_at<const char, 0x10110628u>()
                                     : botw::global_ptr_at<const char, 0x10110640u>(),
                             params.ptr());
            mFlag4C = static_cast<u8>((mFlag4C & static_cast<u8>(~0x01u)) | 0x02u);
            fieldAt<be<u32>>(this, 0x38u) = fieldAt<be<u32>>(data, 0x48u);
            destroyHorseInlineParams(params.ptr());
            botw::abi::call<void>(0x030bb69cu, data);
        }
        recordHorseSender(horse, message);
        return true;

    case 0x03800003u:
    case 0x03800004u:
        if ((mFlag4C & 0x10u) == 0u) {
            void* data = msgData(message);
            botw::abi::call<void>(0x030bb668u, data);
            fieldAt<be<u32>>(this, 0x2cu) = fieldAt<be<u32>>(data, 0x3cu);
            fieldAt<be<u32>>(this, 0x30u) = fieldAt<be<u32>>(data, 0x40u);
            fieldAt<be<u32>>(this, 0x34u) = fieldAt<be<u32>>(data, 0x44u);
            if (!aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x10110630u>())) {
                botw::GuestLocal<ksys::act::ai::InlineParamPack> params{};
                initHorseInlineParams(params.ptr());
                botw::GuestLocal<sead::SafeString> pos_key(
                    botw::global_ptr_at<const char, 0x1011066cu>());
                botw::abi::call<void>(0x030ec7dcu, params.ptr(), &mVec2C, pos_key.ptr(), -1);
                if (msgType(message) == 0x03800004u) {
                    aiChangeChildRaw(this, botw::global_ptr_at<const char, 0x10110678u>(),
                                     params.ptr());
                    mFlag4C = static_cast<u8>(mFlag4C | 0x0au);
                } else {
                    aiChangeChildRaw(this, botw::global_ptr_at<const char, 0x10110698u>(),
                                     params.ptr());
                    mFlag4C = static_cast<u8>((mFlag4C & static_cast<u8>(~0x08u)) | 0x02u);
                }
                destroyHorseInlineParams(params.ptr());
            }
            mFlag4C = static_cast<u8>(mFlag4C & static_cast<u8>(~0x01u));
            botw::abi::call<void>(0x030bb69cu, data);
        }
        recordHorseSender(horse, message);
        return true;

    case 0x0380000fu:
        if ((mFlag4C & 0x10u) == 0u) {
            void* data = msgData(message);
            botw::abi::call<void>(0x030bb668u, data);
            botw::GuestLocal<ksys::act::ai::InlineParamPack> params{};
            initHorseInlineParams(params.ptr());
            botw::GuestLocal<sead::SafeString> pos_key(
                botw::global_ptr_at<const char, 0x1011066cu>());
            botw::abi::call<void>(0x030ec7dcu, params.ptr(), static_cast<u8*>(data) + 0x3cu,
                                  pos_key.ptr(), -1);
            aiChangeChildRaw(this, botw::global_ptr_at<const char, 0x10110630u>(), params.ptr());
            botw::GuestLocal<be<u32>> reply_type(0x03800027u);
            const u32 sender_addr = virtualCall<u32>(&message, 0u, 1u);
            botw::abi::call<void>(0x03799f44u, rawPtr(mActor), sender_addr, reply_type.ptr(), 0u,
                                  1u);
            mFlag4C = static_cast<u8>((mFlag4C & static_cast<u8>(~0x01u)) | 0x02u);
            destroyHorseInlineParams(params.ptr());
            botw::abi::call<void>(0x030bb69cu, data);
        }
        recordHorseSender(horse, message);
        return true;

    case 0x03800005u:
        if ((mFlag4C & 0x10u) == 0u) {
            void* data = msgData(message);
            botw::abi::call<void>(0x030bb668u, data);
            auto& nan_guard = botw::global_at<be<u32>, 0x10485d38u>();
            if (static_cast<u32>(nan_guard) == 0u) {
                nan_guard = 1u;
                botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
            }
            const u32 nan_bits = static_cast<u32>(botw::global_at<be<u32>, 0x10486b1cu>());
            fieldAt<be<u32>>(this, 0x2cu) = nan_bits;
            fieldAt<be<u32>>(this, 0x30u) = nan_bits;
            fieldAt<be<u32>>(this, 0x34u) = nan_bits;
            if (!aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x10110630u>())) {
                mTarget48 = nullptr;
                if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x10110640u>())) {
                    auto* child = vcallGetCurrentChild();
                    botw::GuestLocal<sead::SafeString> actor_key(
                        botw::global_ptr_at<const char, 0x10110660u>());
                    const void* default_val = botw::abi::call<const void*>(
                        ksys::act::ai::ActionBase::kGetDefaultBaseProcLink);
                    botw::GuestLocal<ksys::act::ai::GhsPmf> getter{};
                    getter->delta = 0;
                    getter->index = -1;
                    getter->fn_or_vptr_off = 0x026c05bcu;
                    child->getDynamicParamImpl<0x026c0750u, false>(&mTarget48, actor_key.ptr(),
                                                                   getter.ptr(), default_val);
                }
                botw::GuestLocal<ksys::act::ai::InlineParamPack> params{};
                initHorseInlineParams(params.ptr());
                botw::GuestLocal<sead::SafeString> pos_key(
                    botw::global_ptr_at<const char, 0x10110650u>());
                botw::abi::call<void>(0x030ec7dcu, params.ptr(), static_cast<u8*>(data) + 0x3cu,
                                      pos_key.ptr(), -1);
                aiChangeChildRaw(this, botw::global_ptr_at<const char, 0x101106b0u>(),
                                 params.ptr());
                mFlag4C = static_cast<u8>(mFlag4C | 0x02u);
                destroyHorseInlineParams(params.ptr());
            }
            mFlag4C = static_cast<u8>(mFlag4C & static_cast<u8>(~0x01u));
            botw::abi::call<void>(0x030bb69cu, data);
        }
        recordHorseSender(horse, message);
        return true;

    case 0x03800007u:
    case 0x0380000au:
        if (msgType(message) == 0x03800007u && virtualCall<u32>(&message, 0u, 4u) != 0u) {
            mFlag4C = static_cast<u8>(mFlag4C | 0x11u);
        } else {
            if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x10110630u>())) {
                recordHorseSender(horse, message);
                mFlag4C = static_cast<u8>(mFlag4C & static_cast<u8>(~0x01u));
                return true;
            }
            mFlag4C = static_cast<u8>(mFlag4C & static_cast<u8>(~0x01u));
        }
        {
            const bool use_alt =
                aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x10110628u>()) ||
                aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x101106d8u>());
            aiChangeChildRaw(this,
                             use_alt ? botw::global_ptr_at<const char, 0x101106d8u>()
                                     : botw::global_ptr_at<const char, 0x10110638u>(),
                             nullptr);
        }
        recordHorseSender(horse, message);
        return true;

    default:
        return false;
    }
}

void HorseRiddenByNPC::loadParams_() {
    botw::abi::call<void>(0x032c1900u, this); // uking::ai::HorseRiddenByNPCBase::loadParams_
    getStaticParam(&mNavMeshCharacterScaleAtPrecise_s, "NavMeshCharacterScaleAtPrecise");
}

bool HorseRiddenByNPC::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x032c15c0u, this, heap);
}

bool HorseRiddenByNPC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5e4u, 0x1048c5e8u, 0x101105c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c5dcu, 0x1048c5e0u, 0x101105a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110588u>>(type);
}

BOTW_EXPORT(0x026bd8c8, &HorseRiddenByNPC::enter_);
BOTW_EXPORT(0x026bdd90, &HorseRiddenByNPC::leave_);
BOTW_EXPORT(0x026bdf64, &HorseRiddenByNPC::handleMessage_);
BOTW_EXPORT(0x026beadc, &HorseRiddenByNPC::loadParams_);

BOTW_EXPORT(0x026bd870, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026bd8c4, &HorseRiddenByNPC::init_);
BOTW_EXPORT(0x026c08e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c0928, &HorseRiddenByNPC::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
