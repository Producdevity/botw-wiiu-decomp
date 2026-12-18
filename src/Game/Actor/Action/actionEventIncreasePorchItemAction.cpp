// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreasePorchItemAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

[[maybe_unused]] void initFixedStringFromConst(sead::FixedSafeString<128>* dst, u32 src_cstr_addr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> src(sead::SafeString::NoInitTag{});
    src->mStringTop = gptr<const char>::from_raw(src_cstr_addr);
    src->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

    dst->mStringTop = dst->mBuffer;
    dst->mVtable = gptr<const void>::from_raw(0x10263950u);
    dst->mBufferSize = 128;
    botw::abi::call<void>(0x030b0fbcu, dst);
    dst->mVtable = gptr<const void>::from_raw(0x102a5368u);

    detail::vcallAt<void>(src.ptr(), 0x04, 0x1c);
    char* dst_ptr = const_cast<char*>(dst->mStringTop.get());
    const char* src_ptr = src->mStringTop.get();
    if (dst_ptr != src_ptr) {
        detail::vcallAt<void>(src.ptr(), 0x04, 0x1c);
        const char* scan = src->mStringTop.get();
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        s32 len = 0;
        if (static_cast<u8>(scan[0]) != nul) {
            for (;;) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                if (static_cast<u8>(scan[len]) == nul) {
                    break;
                }
            }
        }
        const s32 buf_size = static_cast<s32>(dst->mBufferSize);
        if (len >= buf_size) {
            len = buf_size - 1;
        }
        botw::abi::call<void>(0x04004fd0u, dst_ptr, src_ptr, len, 0u);
        dst_ptr[len] = static_cast<char>(nul);
    }
    dst->mVtable = gptr<const void>::from_raw(0x102a5398u);
#else
    (void)dst;
    (void)src_cstr_addr;
#endif
}

[[maybe_unused]] bool isEqualToConst(const sead::SafeString& lhs, u32 rhs_cstr_addr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::NoInitTag{});
    rhs->mStringTop = gptr<const char>::from_raw(rhs_cstr_addr);
    rhs->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    const char* a = lhs.cstr();
    detail::vcallAt<void>(rhs.ptr(), 0x04, 0x1c);
    const char* b = rhs->cstr();
    if (a == b) {
        return true;
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb) {
            return false;
        }
        if (ca == nul) {
            return true;
        }
    }
    return false;
#else
    (void)lhs;
    (void)rhs_cstr_addr;
    return false;
#endif
}

} // namespace

bool EventIncreasePorchItemAction::oneShot_() {
#if BOTW_GUEST_LAYOUT
    detail::vcallAt<void>(&mPorchItemName_d, 0x04, 0x1c);
    auto* mgr = detail::readGlobalPtr(0x1046ca84u);
    if (botw::abi::call<u32>(0x0310e844u, mgr, detail::ptrOf(mPorchItemName_d.mStringTop),
                             0x30a3552eu) != 0u) {
        botw::GuestLocal<sead::FixedSafeString<128>> s1(sead::SafeString::NoInitTag{});
        botw::GuestLocal<sead::FixedSafeString<128>> s2(sead::SafeString::NoInitTag{});
        botw::GuestLocal<sead::FixedSafeString<128>> s3(sead::SafeString::NoInitTag{});
        initFixedStringFromConst(s1.ptr(), 0x102a53d0u);
        initFixedStringFromConst(s2.ptr(), 0x102a53d0u);
        initFixedStringFromConst(s3.ptr(), 0x102a53d0u);
        botw::abi::call<void>(0x031f6aa0u, detail::ptrOf(mActor), s2.ptr(), s3.ptr());
        botw::abi::call<void>(0x031f6c6cu, detail::ptrOf(mActor), s1.ptr());
        return false;
    }

    bool is_special = false;
    if (detail::readField<s32>(detail::ptrOf(mValue_d), 0) == 1) {
        if (isEqualToConst(mPorchItemName_d, 0x102a53e8u) ||
            isEqualToConst(mPorchItemName_d, 0x102a53d4u)) {
            is_special = true;
        }
    }

    if (is_special) {
        botw::abi::call<void>(0x0339c378u, 0u, &mPorchItemName_d);
        return true;
    }

    const s32 count = detail::readField<s32>(detail::ptrOf(mValue_d), 0);
    if (botw::abi::call<u32>(0x03392298u, &mPorchItemName_d, count) == 0u) {
        return false;
    }
    const s32 count_add = detail::readField<s32>(detail::ptrOf(mValue_d), 0);
    botw::abi::call<void>(0x033922bcu, &mPorchItemName_d, count_add);
    return true;
#else
    return true;
#endif
}

void EventIncreasePorchItemAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
}

bool EventIncreasePorchItemAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd78u, 0x10492c80u, 0x102a5358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5338u>>(type);
}

BOTW_EXPORT(0x032b3e08, &EventIncreasePorchItemAction::oneShot_);
BOTW_EXPORT(0x032b42d0, &EventIncreasePorchItemAction::loadParams_);
BOTW_EXPORT(0x032b4b9c, &EventIncreasePorchItemAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b4c58, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
