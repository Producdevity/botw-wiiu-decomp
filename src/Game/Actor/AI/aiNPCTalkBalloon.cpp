#include "Game/Actor/AI/aiNPCTalkBalloon.h"

#include <array>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace {

struct BalloonInlineParamPackStorage {
    alignas(4) u8 mEntries[52 * 32];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(BalloonInlineParamPackStorage, 0x684);

void setTalkBalloonTargetPos(ksys::act::ai::ActionBase* child, const void* target_pos,
                             u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    ksys::act::ai::GhsPmf pmf{};
    pmf.delta = 0;
    pmf.index = -1;
    pmf.fn_or_vptr_off = 0x027ca6ecu;

    ksys::act::ai::ActionBase* node = child;
    do {
        if (node->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = node->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = node->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(pmf);
                botw::abi::call<bool>(0x027cabf4u, sub, target_pos, key.ptr(), pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x027ca6ecu, &node->mParams, target_pos, key.ptr());
        if (node->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        node = node->vcallGetCurrentChild();
    } while (node != nullptr);
}

s32 calcBalloonStrLen(const char* str, u8 nul) {
    if (static_cast<u8>(str[0]) == nul)
        return 0;
    s32 len = 0;
    do {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
        ++str;
    } while (static_cast<u8>(str[0]) != nul);
    return len;
}

s32 findLastBalloonDelim(const sead::SafeString& msg, const sead::SafeString& delim, u8 nul) {
    msg.callAssureTermination();
    const s32 msg_len = calcBalloonStrLen(msg.cstr(), nul);
    delim.callAssureTermination();
    const s32 delim_len = calcBalloonStrLen(delim.cstr(), nul);

    s32 idx = msg_len - delim_len;
    if (idx < 0)
        return -1;

    const char* const msg_top = msg.cstr();
    s32 remaining = idx + 1;
    do {
        botw::GuestLocal<sead::SafeString> sub_str(msg_top + idx);
        sub_str->callAssureTermination();
        sub_str->callAssureTermination();
        const char* lhs = sub_str->cstr();
        delim.callAssureTermination();
        const char* rhs = delim.cstr();

        if (lhs == rhs || delim_len <= 0)
            return idx;

        s32 rem_cmp = delim_len;
        u8 ch1 = static_cast<u8>(lhs[0]);
        u8 ch2 = static_cast<u8>(rhs[0]);
        if (ch1 == ch2) {
            while (true) {
                if (ch1 == nul)
                    return idx;
                --rem_cmp;
                if (rem_cmp == 0)
                    return idx;
                ++lhs;
                ++rhs;
                ch1 = static_cast<u8>(lhs[0]);
                ch2 = static_cast<u8>(rhs[0]);
                if (ch1 != ch2)
                    break;
            }
        }
        --remaining;
        --idx;
    } while (remaining != 0);

    return -1;
}

} // namespace

void NPCTalkBalloon::calc_() {
    const f32 threshold = botw::global_at<be<f32>, 0x10132390u>();
    if (mIsShown != 0u && static_cast<f32>(mTimer38[0]) > threshold)
        botw::abi::call<void>(0x037924b4u, mTimer38.data());

    botw::GuestLocal<sead::SafeString> wait_key(sead::SafeString::fromGuestAddr(0x101323c0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, wait_key.ptr()) != 0u) {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child)) {
            botw::GuestLocal<BalloonInlineParamPackStorage> pack;
            botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x027ca754u);
            pack->mCount = 0;

            const u8 nul = botw::global_at<u8, 0x10263a00u>();
            botw::GuestLocal<sead::SafeString> key_str(
                sead::SafeString::fromGuestAddr(0x101323a8u));
            if (static_cast<u8>(mSpeakerName.cstr()[0]) == nul) {
                botw::GuestLocal<sead::SafeString> default_name(
                    sead::SafeString::fromGuestAddr(0x10132398u));
                default_name->callAssureTermination();
                botw::abi::call<void>(0x030ec604u, pack.ptr(), default_name->cstr(), key_str.ptr(),
                                      0u, 0xffffffffu);
            } else {
                mSpeakerName.callAssureTermination();
                botw::abi::call<void>(0x030ec604u, pack.ptr(), mSpeakerName.cstr(), key_str.ptr(),
                                      0u, 0xffffffffu);
            }

            botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<u8, 0x101323a0u>(),
                                  pack.ptr());
            botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x027ca7f0u, 0u, 0u);
        }

        setTalkBalloonTargetPos(vcallGetCurrentChild(), rawPtr(mTargetPos_d), 0x101323b4u);
        return;
    }

    botw::GuestLocal<sead::SafeString> talk_key(sead::SafeString::fromGuestAddr(0x101323a0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, talk_key.ptr()) == 0u)
        return;

    if (mIsShown == 0u) {
        botw::abi::call<void>(0x037924b4u, mDelayTimer44.data());
        if (static_cast<f32>(mDelayTimer44[0]) > threshold)
            return;

        auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047b054u>());
        if (mgr == nullptr)
            return;

        const u8 nul = botw::global_at<u8, 0x10263a00u>();
        botw::GuestLocal<sead::SafeString> delim(sead::SafeString::fromGuestAddr(0x10132394u));
        const s32 split_idx = findLastBalloonDelim(mMessageId_d, *delim, nul);
        if (split_idx <= 0) {
            setFailed();
            return;
        }

        botw::GuestLocal<sead::FixedSafeString<64>> prefix(0x10263950u);
        prefix->mBuffer[0] = static_cast<char>(nul);
#if BOTW_GUEST_LAYOUT
        prefix->mVtable = botw::global_ptr_at<u8, 0x101322f0u>();
#endif
        mMessageId_d.callAssureTermination();
        botw::GuestLocal<sead::SafeString> msg_view(mMessageId_d.cstr());
        msg_view->callAssureTermination();

        char* dst_buf = const_cast<char*>(prefix->cstr());
        const char* src_buf = msg_view->cstr();
        if (dst_buf != src_buf) {
            s32 copy_len = split_idx;
            const s32 buf_size = static_cast<s32>(prefix->mBufferSize);
            if (copy_len >= buf_size)
                copy_len = buf_size - 1;
            botw::abi::call<void>(0x04004fd0u, dst_buf, src_buf, static_cast<u32>(copy_len), 0u);
            dst_buf[copy_len] = static_cast<char>(nul);
        }

        mMessageId_d.callAssureTermination();
        botw::GuestLocal<sead::SafeString> suffix(mMessageId_d.cstr() + split_idx + 1);
        const f32 fade_time = botw::global_at<be<f32>, 0x10132388u>();
        botw::abi::call<void>(0x035fe518u, mgr, prefix.ptr(), suffix.ptr(), rawPtr(mActor), 0u,
                              fade_time);
        mIsShown = 1u;
        return;
    }

    if (botw::abi::call<u32>(0x037b88c4u, this, 0u, 0u) != 0u) {
        setFinished();
        return;
    }

    botw::GuestLocal<sead::SafeString> anim_name(botw::global_at<sead::SafeString, 0x10132288u>());
    void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    if (botw::abi::call<u32>(0x03712d8cu, sub394, 0u, 0u, anim_name.ptr()) != 0u &&
        !(static_cast<f32>(mTimer38[0]) > threshold)) {
        setFinished();
    }
}

void NPCTalkBalloon::leave_() {
    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047b054u>())) {
        if (botw::abi::call<bool>(0x035fd888u, mgr, rawPtr(mActor)))
            botw::abi::call<void>(0x035fed0cu, mgr, rawPtr(mActor), 0u);
    }
}

bool NPCTalkBalloon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ced4u, 0x1048ced0u, 0x101322b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101322a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132290u>>(type);
}

void NPCTalkBalloon::loadParams_() {
    getStaticParam(&mDurationTime_s, "DurationTime");
    getStaticParam(&mDelayFrame_s, "DelayFrame");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x027c9a2c, &NPCTalkBalloon::calc_);
BOTW_EXPORT(0x027ca1bc, &NPCTalkBalloon::loadParams_);
BOTW_EXPORT(0x027c96a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ca158, &NPCTalkBalloon::leave_);
BOTW_EXPORT(0x027cad40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027cad7c, &aiPostLeave);
BOTW_EXPORT(0x027cad88, &NPCTalkBalloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
