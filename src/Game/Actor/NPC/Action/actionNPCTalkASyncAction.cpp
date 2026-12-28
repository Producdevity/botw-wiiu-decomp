// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/Action/actionNPCTalkASyncAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

s32 calcNpcTalkStrLen(const char* str, u8 nul) {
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

s32 findLastNpcTalkDelim(const sead::SafeString& msg, const sead::SafeString& delim, u8 nul) {
    msg.callAssureTermination();
    const s32 msg_len = calcNpcTalkStrLen(msg.cstr(), nul);
    delim.callAssureTermination();
    const s32 delim_len = calcNpcTalkStrLen(delim.cstr(), nul);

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

bool NPCTalkASyncAction::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1047b054u);
    if (mgr == nullptr)
        return true;

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    botw::GuestLocal<sead::SafeString> delim(sead::SafeString::fromGuestAddr(0x102b0d68u));
    const s32 split_idx = findLastNpcTalkDelim(mMessageId_d, *delim, nul);
    if (split_idx <= 0)
        return true;

    botw::GuestLocal<sead::FixedSafeString<256>> prefix(0x10263950u);
    prefix->mBuffer[0] = static_cast<char>(nul);
#if BOTW_GUEST_LAYOUT
    prefix->mVtable = gptr<const void>::from_raw(0x102b0d28u);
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
        botw::abi::call<void>(0x0434bff8u, dst_buf, src_buf, static_cast<u32>(copy_len), 0u);
        dst_buf[copy_len] = static_cast<char>(nul);
    }

    botw::abi::call<void>(0x035fed0cu, mgr, detail::ptrOf(mActor), 0u);

    mMessageId_d.callAssureTermination();
    const char* msg_cstr = mMessageId_d.cstr();
    const s32 msg_len = calcNpcTalkStrLen(msg_cstr, nul);
    const s32 suffix_offset = split_idx + 1;
    const char* suffix_ptr = (suffix_offset >= 0 && suffix_offset <= msg_len)
                                 ? (msg_cstr + suffix_offset)
                                 : botw::global_ptr_at<const char, 0x10263a00u>();
    botw::GuestLocal<sead::SafeString> suffix(suffix_ptr);

    const f32 disp_frame = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mDispFrame_d)));
    const u32 is_checked =
        static_cast<u32>(*reinterpret_cast<const u8*>(detail::ptrOf(mIsChecked_d)));
    botw::abi::call<void>(0x035fe518u, mgr, prefix.ptr(), suffix.ptr(), detail::ptrOf(mActor),
                          is_checked, disp_frame);
    return true;
}

void NPCTalkASyncAction::loadParams_() {
    getDynamicParam(&mDispFrame_d, "DispFrame");
    getDynamicParam(&mIsChecked_d, "IsChecked");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool NPCTalkASyncAction::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

BOTW_EXPORT(0x03325de8, &NPCTalkASyncAction::oneShot_);
BOTW_EXPORT(0x03326190, &NPCTalkASyncAction::init_);
BOTW_EXPORT(0x03326198, &NPCTalkASyncAction::loadParams_);

} // namespace uking::action
