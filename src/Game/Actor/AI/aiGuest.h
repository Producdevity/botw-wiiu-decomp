// Wii U v208 guest-object helpers shared by uking::ai method implementations.
#pragma once

#include <utility>

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadRuntimeTypeInfo.h"
#include "random/seadRandom.h"

namespace uking::ai {

inline constexpr u32 kAiChangeChildByName = 0x037b8284u;
inline constexpr u32 kAiChangeChildByIdx = 0x037b7e9cu;
inline constexpr u32 kAiIsCurrentChild = 0x037b82e8u;
inline constexpr u32 kActionSetFinished = 0x030ea2ccu;
inline constexpr u32 kActionSetFailed = 0x030ea2e0u;

// Field of an object whose class layout is not modeled in this repository yet.
template <typename T> T& fieldAt(const void* obj, u32 offset) {
    return *reinterpret_cast<T*>(const_cast<u8*>(static_cast<const u8*>(obj)) + offset);
}

// Guest-stack storage for escaping local buffers (Vector3f, SafeString, out-params).
template <u32 Size> struct LocalStorage {
    u8 raw[Size];
};

// Uniformly unwrap gptr<T> (BOTW_GUEST_LAYOUT) and T* (BOTW_NATIVE_LAYOUT) to T*.
template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept { return ptr.get(); }
#endif

// GHS virtual call through the vptr stored at `vptr_offset` of `obj`. GHS vtable entries are
// 8 bytes ({s16 delta, s16 index, u32 fn}) after an 8-byte header, so slot N's function word is
// at vptr + 0x0C + N * 8.
template <typename R, typename... Args>
R virtualCall(const void* obj, u32 vptr_offset, u32 slot, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = fieldAt<be<u32>>(obj, vptr_offset);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0Cu + slot * 8u);
    return botw::abi::call<R>(fn, obj, std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptr_offset;
    (void)slot;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

// GHS virtual call where the receiver `this_ptr` differs from `vptr_obj` (e.g. subobject vptr).
template <typename R, typename ThisT, typename... Args>
R virtualCallThis(const void* vptr_obj, u32 vptr_offset, u32 slot, ThisT&& this_ptr,
                  Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = fieldAt<be<u32>>(vptr_obj, vptr_offset);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0Cu + slot * 8u);
    return botw::abi::call<R>(fn, std::forward<ThisT>(this_ptr), std::forward<Args>(args)...);
#else
    (void)vptr_obj;
    (void)vptr_offset;
    (void)slot;
    (void)this_ptr;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

// sead::DynamicCast: the target's RuntimeTypeInfo static is initialized first, then
// checkDerivedRuntimeTypeInfo (vtable slot 0) is queried.
template <typename Node, typename T> T* dynamicCast(T* obj, u32 vptr_offset) {
    const auto* type = Node::get();
    if (!obj)
        return nullptr;
    return virtualCall<bool>(obj, vptr_offset, 0, type) ? obj : nullptr;
}

inline sead::Random* globalRandom() { return botw::global_at<gptr<sead::Random>, 0x1046c948u>(); }

inline u32 randomU32(sead::Random* rng, u32 max) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    return static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(max)) >> 32);
}

inline f32 randomF32(sead::Random* rng) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 bits = (r >> 9) | 0x3f800000u;
    f32 f{};
    std::memcpy(&f, &bits, sizeof(f));
    return f - 1.0f;
}

// Returns the guest .rodata string pointer under BOTW_GUEST_LAYOUT (needed when a string contains
// non-ASCII UTF-8 bytes such as Japanese child names) and the literal under BOTW_NATIVE_LAYOUT.
template <u32 GuestAddr> inline const char* rodataStr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return botw::guest_to_host<const char>(GuestAddr);
#else
    return literal;
#endif
}

inline bool aiChangeChildRaw(ksys::act::ai::Ai* self, const char* guest_name,
                             ksys::act::ai::InlineParamPack* params = nullptr) {
    return botw::abi::call<bool>(kAiChangeChildByName, self, guest_name, params);
}

inline bool aiIsCurrentChildRaw(const ksys::act::ai::Ai* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

inline bool aiChangeChild(ksys::act::ai::Ai* self, const char* name,
                          ksys::act::ai::InlineParamPack* params = nullptr) {
    botw::GuestCString cs(name);
    return botw::abi::call<bool>(kAiChangeChildByName, self, cs.cstr(), params);
}

inline bool aiChangeChildIdx(ksys::act::ai::Ai* self, u32 idx,
                             ksys::act::ai::InlineParamPack* params = nullptr) {
    return botw::abi::call<bool>(kAiChangeChildByIdx, self, idx, params);
}

inline bool aiIsCurrentChild(const ksys::act::ai::Ai* self, const char* name) {
    botw::GuestCString cs(name);
    botw::GuestLocal<sead::SafeString> key(cs.cstr());
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

inline void aiSetFinished(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(kActionSetFinished, self);
}

inline void aiSetFailed(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(kActionSetFailed, self);
}

inline bool aiIsChildFailed(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0Cu, 3);
}

inline bool aiIsChildFinished(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0Cu, 4);
}

inline bool aiIsChildChangeable(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0Cu, 5);
}

inline ksys::act::ai::ActionBase* aiGetChild(const ksys::act::ai::Ai* self, u32 idx) {
#if BOTW_GUEST_LAYOUT
    u32 addr = self->mChildren.mBuffer.raw();
    if (idx < static_cast<u32>(static_cast<s32>(self->mChildren.mSize)))
        addr += idx * 4u;
    return botw::guest_to_host<gptr<ksys::act::ai::ActionBase>>(addr)->get();
#else
    return self->getChild(static_cast<s32>(idx));
#endif
}

inline u32 msgType(const ksys::Message& msg) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*virtualCall<const be<u32>*>(&msg, 0u, 3u));
#else
    (void)msg;
    return 0u;
#endif
}

inline void* msgData(const ksys::Message& msg) { return virtualCall<void*>(&msg, 0u, 4u); }

inline const void* msgSender(const ksys::Message& msg) {
    return virtualCall<const void*>(&msg, 0u, 1u);
}

} // namespace uking::ai
