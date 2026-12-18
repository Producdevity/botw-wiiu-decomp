// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCreateParaShawlSetToPlayer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

[[maybe_unused]] void copyIntoFixedString(sead::FixedSafeString<64>* dst_str, u32 src_guest_addr,
                                          u8 null_ch) {
    botw::GuestLocal<sead::SafeString> src_ss;
#if BOTW_GUEST_LAYOUT
    src_ss->mStringTop = gptr<const char>::from_raw(src_guest_addr);
    src_ss->mVtable = gptr<const void>::from_raw(0x10263910u);
#else
    (void)src_guest_addr;
    src_ss->mStringTop = "";
#endif
    char* dst = const_cast<char*>(detail::ptrOf(dst_str->mStringTop));
    detail::vcallAt<void>(src_ss.ptr(), 0x04, 0x1c);
    const char* src = detail::ptrOf(src_ss->mStringTop);
    if (dst == src) {
        return;
    }
    detail::vcallAt<void>(src_ss.ptr(), 0x04, 0x1c);
    const char* p = detail::ptrOf(src_ss->mStringTop);
    s32 len = 0;
    if (static_cast<u8>(p[0]) != null_ch) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ++p;
            if (static_cast<u8>(*p) == null_ch)
                break;
        }
    }
    const s32 cap = static_cast<s32>(dst_str->mBufferSize);
    if (!(len < cap))
        len = cap - 1;
    botw::abi::call<void>(0x0200bfccu, dst, src, static_cast<u32>(len), 0);
    detail::writeField<u8>(dst, len, null_ch);
}

} // namespace

bool EventCreateParaShawlSetToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488328u, 0x1048832cu, 0x1003d264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d1ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d1dcu>>(type);
}

bool EventCreateParaShawlSetToPlayer::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void EventCreateParaShawlSetToPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* mgr1 = detail::readGlobalPtr(0x1047c250u);
    if (!mgr1) {
        detail::setFailed(this);
        return;
    }
    void* player = botw::abi::call<void*>(0x03792364u, mgr1);
    if (!player) {
        detail::setFailed(this);
        return;
    }
    void* mgr2 = detail::readGlobalPtr(0x1047c2b8u);
    if (!mgr2) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> actor_name;
    actor_name->mStringTop = actor_name->mBuffer;
#if BOTW_GUEST_LAYOUT
    actor_name->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    actor_name->mBufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, actor_name.ptr());
    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    actor_name->mBuffer[0] = static_cast<char>(null_ch);
#if BOTW_GUEST_LAYOUT
    actor_name->mVtable = gptr<const void>::from_raw(0x1003d22cu);
#endif

    const u32 type = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mParaShawlType_d)));
    if (type == 0u) {
        copyIntoFixedString(actor_name.ptr(), 0x1003d284u, null_ch);
    } else if (type == 1u) {
        copyIntoFixedString(actor_name.ptr(), 0x1003d2a4u, null_ch);
    } else if (type == 2u) {
        copyIntoFixedString(actor_name.ptr(), 0x1003d290u, null_ch);
    } else {
        detail::setFailed(this);
        return;
    }

    detail::vcallAt<void>(actor_name.ptr(), 0x04, 0x1c);
    botw::abi::call<void>(0x037b5e8cu, mgr2, detail::ptrOf(actor_name->mStringTop), player,
                          detail::fieldPtr(this, 0x14), 0u, 0u, 2u);
}

void EventCreateParaShawlSetToPlayer::leave_() {}

void EventCreateParaShawlSetToPlayer::loadParams_() {
    getDynamicParam(&mParaShawlType_d, "ParaShawlType");
}

BOTW_EXPORT(0x021a1238, &EventCreateParaShawlSetToPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021a0498, &EventCreateParaShawlSetToPlayer::init_);
BOTW_EXPORT(0x021a04a0, &EventCreateParaShawlSetToPlayer::enter_);
BOTW_EXPORT(0x021a0a60, &EventCreateParaShawlSetToPlayer::leave_);
BOTW_EXPORT(0x021a0a64, &EventCreateParaShawlSetToPlayer::loadParams_);

} // namespace uking::action
