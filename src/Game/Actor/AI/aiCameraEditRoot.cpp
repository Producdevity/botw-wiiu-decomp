#include "Game/Actor/AI/aiCameraEditRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void CameraEditRoot::calc_() {
    botw::GuestLocal<be<s32>> mode(0);
    botw::abi::call<void>(0x02bfb664u, this, mode.ptr());

    botw::GuestLocal<sead::FixedSafeString<128>> child_name(sead::SafeString::NoInitTag{});
    child_name->mStringTop = child_name->mBuffer;
    child_name->mBufferSize = 128;
#if BOTW_GUEST_LAYOUT
    child_name->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif

    botw::GuestLocal<sead::SafeString> base_name(
        rawPtr(botw::global_at<gptr<const char>, 0x10216550u>()));
    botw::abi::call<void>(0x030b0fbcu, child_name.ptr());
#if BOTW_GUEST_LAYOUT
    child_name->mVtable = gptr<const void>::from_raw(0x101bd6d4u);
#endif

    base_name->callAssureTermination();
    if (rawPtr(child_name->mStringTop) != rawPtr(base_name->mStringTop)) {
        base_name->callAssureTermination();
        const char* src = rawPtr(base_name->mStringTop);
        const u8 nul = botw::global_at<u8, 0x10263a00u>();
        s32 len = 0;
        while (static_cast<u8>(src[len]) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 buf_size = static_cast<s32>(child_name->mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        char* dst = const_cast<char*>(rawPtr(child_name->mStringTop));
        botw::abi::call<void>(0x04004fd0u, dst, src, static_cast<u32>(len), 0u);
        dst[len] = static_cast<char>(nul);
    }

#if BOTW_GUEST_LAYOUT
    child_name->mVtable = gptr<const void>::from_raw(0x101bd704u);
#endif
    const s32 mode_val = static_cast<s32>(*mode);
    if (mode_val != 0) {
        botw::abi::call<void>(0x02c093ecu, mode_val);
        const char* suffix = botw::abi::call<const char*>(0x02c095bcu, mode_val);
        botw::abi::call<void>(0x030b0e10u, child_name.ptr(),
                              botw::global_ptr_at<const char, 0x101bd75cu>(), suffix);
    }

    child_name->callAssureTermination();
    botw::GuestLocal<sead::SafeString> key(rawPtr(child_name->mStringTop));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
        child_name->callAssureTermination();
        aiChangeChildRaw(this, rawPtr(child_name->mStringTop), nullptr);
    }
}

bool CameraEditRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490168u, 0x10490640u, 0x101bd6c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101bd6b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bd6a4u>>(type);
}

BOTW_EXPORT(0x02bfb5ec, (&constructAiZero<CameraEditRoot, kAiCtor, 0x101bd768u>));
BOTW_EXPORT(0x02bfb6fc, &CameraEditRoot::calc_);
BOTW_EXPORT(0x02bfb950, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02bfb98c, &aiPostLeave);
BOTW_EXPORT(0x02bfbb68, &CameraEditRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bfbc24, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
