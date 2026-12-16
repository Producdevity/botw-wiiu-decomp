// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantStageRotate.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include <cstring>

namespace uking::ai {

namespace {

struct StageRotateActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsList394{};
};
BOTW_CHECK_OFFSET(StageRotateActorView, mAsList394, 0x394);

struct StageRotateAsArg {
    be<u32> mVal0{};
    be<u32> mVal4{};
};
BOTW_CHECK_SIZE(StageRotateAsArg, 0x08);

struct StageRotateChildNode {
    BOTW_PAD(0x00, 0x04);
    u8 mSub4[0x07]{};
    u8 mFlags0B{};
};
BOTW_CHECK_OFFSET(StageRotateChildNode, mSub4, 0x04);
BOTW_CHECK_OFFSET(StageRotateChildNode, mFlags0B, 0x0b);

struct StageRotateMemberFnPtr {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mAddr{};
};
BOTW_CHECK_SIZE(StageRotateMemberFnPtr, 0x08);

struct StageRotateParamPackBuf {
    u8 mEntries[32 * 52]{};
    be<u32> mCount{};
};
BOTW_CHECK_SIZE(StageRotateParamPackBuf, 0x684);

} // namespace

void PriestBossGiantStageRotate::calc_() {
    botw::abi::call<void>(0x027fea34u, this);

    if (mFlag70 != 0u)
        botw::abi::call<void>(0x028216d4u, this);

    u8 send_on_throw = 0u;
    std::memcpy(&send_on_throw, rawPtr(mSendOnThrowASEvent_s), 1);
    if (send_on_throw != 0u) {
        auto* av = reinterpret_cast<StageRotateActorView*>(rawPtr(mActor));
        botw::GuestLocal<StageRotateAsArg> as_arg;
        as_arg->mVal0 = 65535u;
        as_arg->mVal4 = 57763292u;
        if (botw::abi::call<u32>(0x0370f324u, rawPtr(av->mAsList394), 71u, 0u, 0u, 0u, as_arg.ptr(),
                                 1u) != 0u) {
            botw::abi::call<void>(0x02821a88u, this);
        }
    }

    auto* child = vcallSelf<StageRotateChildNode*, 0xd4u>(this);
    if (child == nullptr)
        return;

    void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x1013ef30u>("TargetPos"));
    StageRotateMemberFnPtr fn{};
    fn.mDelta = 0;
    fn.mIndex = -1;
    fn.mAddr = 0x02822520u;

    auto* node = child;
    do {
        if ((node->mFlags0B & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23);
            for (s32 i = 0; i < count; ++i) {
                void* sub = virtualCall<void*>(node, 0x0cu, 29, i);
                botw::GuestLocal<StageRotateMemberFnPtr> fn_copy;
                *fn_copy = fn;
                botw::abi::call<void>(0x028226d0u, sub, target_pos, pos_key.ptr(), fn_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x02822520u, node->mSub4, target_pos, pos_key.ptr());
        if ((node->mFlags0B & 0x10u) == 0u)
            break;
        node = virtualCall<StageRotateChildNode*>(node, 0x0cu, 25);
    } while (node != nullptr);

    botw::GuestLocal<sead::SafeString> start_key(rodataStr<0x1013ef28u>("開始"));
    if (botw::abi::call<u32>(0x037b82e8u, this, start_key.ptr()) != 0u) {
        if (virtualCall<u32>(child, 0x0cu, 4) != 0u || virtualCall<u32>(child, 0x0cu, 3) != 0u) {
            botw::GuestLocal<StageRotateParamPackBuf> pack;
            botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x02822588u);
            pack->mCount = 0u;
            void* pos2 = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
            botw::GuestLocal<sead::SafeString> pos_key2(rodataStr<0x1013ef30u>("TargetPos"));
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos2, pos_key2.ptr(), -1);
            aiChangeChildRaw(this, rodataStr<0x1013ef3cu>("回転終了待機"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
            botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x02822624u, 0u, 0u);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> wait_key(rodataStr<0x1013ef3cu>("回転終了待機"));
    if (botw::abi::call<u32>(0x037b82e8u, this, wait_key.ptr()) != 0u) {
        if ((mFlagsE4 & 0x38u) != 0u) {
            botw::abi::call<void>(0x028217a4u, this);
            botw::abi::call<void>(0x030ea2ccu, this);
        }
    }
}

void PriestBossGiantStageRotate::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mSendCommand_s, "SendCommand");
    getStaticParam(&mSendOnThrowASEvent_s, "SendOnThrowASEvent");
    getStaticParam(&mIsUseStartAction_s, "IsUseStartAction");
}

bool PriestBossGiantStageRotate::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossGiantStageRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d384u, 0x1048d380u, 0x1013eee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013ee54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013ee44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ee34u>>(type);
}

BOTW_EXPORT(0x02822374, &PriestBossGiantStageRotate::loadParams_);

BOTW_EXPORT(0x02821e14, &PriestBossGiantStageRotate::init_);
BOTW_EXPORT(0x02821f08, &PriestBossGiantStageRotate::calc_);
BOTW_EXPORT(0x0282281c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02822880, &PriestBossGiantStageRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
