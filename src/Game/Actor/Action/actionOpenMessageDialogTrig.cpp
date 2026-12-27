// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialogTrig.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void OpenMessageDialogTrig::loadParams_() {
    getDynamicParam(&mCloseDialogOption_d, "CloseDialogOption");
    getDynamicParam(&mIsBecomingSpeaker_d, "IsBecomingSpeaker");
    getDynamicParam(&mIsOverWriteLabelActorName_d, "IsOverWriteLabelActorName");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool OpenMessageDialogTrig::init_(sead::Heap* heap) { return true; }

bool OpenMessageDialogTrig::oneShot_() {
    void* ui_mgr = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (ui_mgr == nullptr) {
        return false;
    }

    if (detail::readBool(*detail::ptrOf(mIsBecomingSpeaker_d))) {
        botw::abi::call<void>(0x02dc8934u, detail::readGlobalPtr(0x1046407cu),
                              detail::ptrOf(mActor));
    }

    if (botw::abi::call<u32>(0x035fd7c8u, ui_mgr) != 0u) {
        botw::abi::call<void>(0x035fede0u, ui_mgr, 0u);
    }

    const s32 sep_pos =
        ui_detail::findLastSubstring(mMessageId_d, sead::SafeString::fromGuestAddr(0x1008cc10u));
    if (sep_pos < 1) {
        return true;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> file_name;
    ui_detail::initFixedSafeString(file_name, 0x1008cbd0u, true);

    mMessageId_d.callAssureTermination();
    char* dst_buf = const_cast<char*>(detail::ptrOf(file_name->mStringTop));
    const char* src_buf = detail::ptrOf(mMessageId_d.mStringTop);
    if (dst_buf != src_buf) {
        s32 copy_len = sep_pos;
        const s32 cap = static_cast<s32>(file_name->mBufferSize);
        if (copy_len >= cap) {
            copy_len = cap - 1;
        }
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x04004fd0u, dst_buf, src_buf, static_cast<u32>(copy_len), 0u);
#else
        if (copy_len > 0) {
            std::memmove(dst_buf, src_buf, static_cast<size_t>(copy_len));
        }
#endif
        dst_buf[copy_len] = ui_detail::nullChar();
    }

    if (detail::readBool(*detail::ptrOf(mIsOverWriteLabelActorName_d))) {
        const s32 idx =
            ui_detail::findSubstring(*file_name, sead::SafeString::fromGuestAddr(0x1008cc12u));
        file_name->callAssureTermination();
        const s32 len = ui_detail::calcSafeStringLength(file_name->cstr());
        s32 cut_len = len - idx - 1;
        if (cut_len >= 0) {
            file_name->callAssureTermination();
            const s32 len2 = ui_detail::calcSafeStringLength(file_name->cstr());
            if (cut_len > len2) {
                cut_len = len2;
            }
            const_cast<char*>(file_name->cstr())[len2 - cut_len] = ui_detail::nullChar();
        }

        file_name->callAssureTermination();
        const s32 cur_len_raw = ui_detail::calcSafeStringLength(file_name->cstr());
        const s32 cur_len = cur_len_raw < 0 ? 0 : cur_len_raw;

        const auto* actor_name =
            detail::fieldPtr<const sead::SafeString>(detail::ptrOf(mActor), 0x04);
        actor_name->callAssureTermination();
        s32 append_len = ui_detail::calcSafeStringLength(actor_name->cstr());
        const s32 avail = static_cast<s32>(file_name->mBufferSize) - cur_len;
        if (append_len >= avail) {
            append_len = avail - 1;
        }
        if (append_len > 0) {
            actor_name->callAssureTermination();
            char* out_ptr = const_cast<char*>(file_name->cstr()) + cur_len;
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(0x04004fd0u, out_ptr, actor_name->cstr(),
                                  static_cast<u32>(append_len), 0u);
#else
            std::memmove(out_ptr, actor_name->cstr(), static_cast<size_t>(append_len));
#endif
            if (cur_len + append_len >= cur_len_raw) {
                const_cast<char*>(file_name->cstr())[cur_len + append_len] = ui_detail::nullChar();
            }
        }
    }

    const u32 opt = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mCloseDialogOption_d)));
    const u8 close_opt = (opt < 4u) ? detail::readGlobal<u8>(0x1008cc0cu + opt) : 2u;
    mMessageId_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> label_name(
        sead::SafeString(mMessageId_d.cstr() + sep_pos + 1));
#if BOTW_GUEST_LAYOUT
    const f32 open_delay = detail::readGlobal<f32>(0x1008cc08u);
#else
    const f32 open_delay = 0.0f;
#endif
    if (botw::abi::call<s32>(0x035fdeacu, ui_mgr, file_name.ptr(), label_name.ptr(),
                             detail::ptrOf(mActor), static_cast<u32>(close_opt), 0u, 0u,
                             open_delay) != 1) {
        return false;
    }

    if (void* mgr2 = detail::readGlobalPtr(0x1047c390u); mgr2 != nullptr) {
        if (void* sub = detail::readPtr(mgr2, 0x48); sub != nullptr) {
            botw::abi::call<void>(0x0358765cu, sub);
        }
    }
    return true;
}

bool OpenMessageDialogTrig::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a02cu, 0x1048a030u, 0x1008cb90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008cb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008cb70u>>(type);
}

BOTW_EXPORT(0x02352abc, &OpenMessageDialogTrig::loadParams_);

BOTW_EXPORT(0x0235226c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023522c0, &OpenMessageDialogTrig::oneShot_);
BOTW_EXPORT(0x02352ab4, &OpenMessageDialogTrig::init_);
BOTW_EXPORT(0x023537d8, &OpenMessageDialogTrig::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
