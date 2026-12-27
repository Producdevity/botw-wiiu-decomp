// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenMessageTips.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventOpenMessageTips::loadParams_() {
    getDynamicParam(&mTipsType_d, "TipsType");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool EventOpenMessageTips::init_(sead::Heap* heap) { return true; }

void EventOpenMessageTips::leave_() {}

bool EventOpenMessageTips::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883fcu, 0x10488400u, 0x1003f5f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f5e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f5d0u>>(type);
}

void EventOpenMessageTips::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x1d, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x1c, static_cast<u8>(0u));
    auto* gval_1 = detail::readGlobalPtr(0x1047b054u);
    if (gval_1 == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x035feca4u, gval_1, 0u);
}

void EventOpenMessageTips::calc_() {
    if (callVirtual<u32>(0x2cu) != 0u || callVirtual<u32>(0x24u) != 0u) {
        return;
    }

    auto* const tips_mgr = detail::readGlobalPtr(0x1047b054u);
    if (tips_mgr == nullptr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }

    if (detail::readField<u8>(this, 0x1d) != 0u) {
        if (botw::abi::call<u32>(0x035fd9b0u, tips_mgr) == 0u) {
            detail::setFinished(this);
            mFlags.set(Flag_Changeable);
        }
        return;
    }

    if (detail::readField<u8>(this, 0x1c) != 0u) {
        if (botw::abi::call<u32>(0x035fd9b0u, tips_mgr) != 0u) {
            detail::writeField<u8>(this, 0x1d, static_cast<u8>(1u));
        }
        return;
    }

    if (botw::abi::call<u32>(0x035fd9b0u, tips_mgr) != 0u) {
        botw::abi::call<void>(0x035fef50u, tips_mgr);
        return;
    }

    botw::GuestLocal<sead::SafeString> sep(sead::SafeString::fromGuestAddr(0x1003f678u));
    const s32 sep_idx = mMessageId_d.rfindIndex(*sep);
    if (sep_idx <= 0) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }

    const s32 tips_type = *mTipsType_d;
    const s32 table_size = detail::readGlobal<s32>(0x104a8c34u);
    if (tips_type < 0 || tips_type >= table_size) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }

    const u32 utips_type = static_cast<u32>(tips_type);
    const u32 utable_size = static_cast<u32>(table_size);
    const void* const table = detail::readGlobalPtr(0x104a8c38u);
    const s32 entry = detail::readField<s32>(
        table, utips_type < utable_size ? static_cast<s32>(utips_type * 8u) : 0);
    if (entry == -1) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> file_name(sead::SafeString::NoInitTag{});
    file_name->mStringTop = file_name->mBuffer;
    file_name->mBufferSize = 64;
    detail::writeField<u32>(file_name.ptr(), 0x04, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, file_name.ptr());
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    char* const dst = const_cast<char*>(detail::ptrOf(file_name->mStringTop));
    file_name->mBuffer[0] = static_cast<char>(nul);
    detail::writeField<u32>(file_name.ptr(), 0x04, 0x1003f640u);

    mMessageId_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> msg_id(
        sead::SafeString(detail::ptrOf(mMessageId_d.mStringTop)));
    msg_id->callAssureTermination();

    const char* const src = detail::ptrOf(msg_id->mStringTop);
    if (dst != src) {
        const s32 cap = static_cast<s32>(file_name->mBufferSize);
        const s32 copy_len = sep_idx < cap ? sep_idx : (cap - 1);
        botw::abi::call<void>(0x0200bfccu, dst, src, static_cast<u32>(copy_len), 0u);
        detail::writeField<u8>(dst, copy_len, nul);
    }

    mMessageId_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> msg_key(sead::SafeString(
        detail::fieldPtr<const char>(detail::ptrOf(mMessageId_d.mStringTop), sep_idx + 1)));
    const u32 cur_tips_type = static_cast<u32>(*mTipsType_d);
    const u32 cur_table_size = detail::readGlobal<u32>(0x104a8c34u);
    const void* const cur_table = detail::readGlobalPtr(0x104a8c38u);
    const s32 tip_id = detail::readField<s32>(
        cur_table, cur_tips_type < cur_table_size ? static_cast<s32>(cur_tips_type * 8u) : 0);
    botw::abi::call<void>(0x035fe664u, tips_mgr, file_name.ptr(), msg_key.ptr(), tip_id);
    detail::writeField<u8>(this, 0x1c, static_cast<u8>(1u));
}

BOTW_EXPORT(0x021acac0, &EventOpenMessageTips::enter_);
BOTW_EXPORT(0x021acae4, &EventOpenMessageTips::calc_);
BOTW_EXPORT(0x021acf54, &EventOpenMessageTips::loadParams_);

BOTW_EXPORT(0x021aca64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021acab8, &EventOpenMessageTips::init_);
BOTW_EXPORT(0x021acf50, &EventOpenMessageTips::leave_);
BOTW_EXPORT(0x021adbf8, &EventOpenMessageTips::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
