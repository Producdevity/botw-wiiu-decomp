// Wii U v208 guest-object helpers shared by uking::ai method implementations.
#pragma once

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <utility>

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "math/seadVector.h"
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

// Pointer to an object whose guest address is kept as an integer.
template <typename T> inline T* ptrFromGuest(u32 addr) noexcept {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<T>(addr);
#else
    return reinterpret_cast<T*>(static_cast<uintptr_t>(addr));
#endif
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

// Espresso frsqrte followed by one Newton-Raphson step.
inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * 0.5);
    return -std::fmaf(estimate_squared, x, -3.0f) * half_estimate;
}

inline f32 dotProduct(const void* a, const void* b) {
    const f32 x = static_cast<f32>(fieldAt<be<f32>>(a, 0x0u)) * fieldAt<be<f32>>(b, 0x0u);
    const f32 y = static_cast<f32>(fieldAt<be<f32>>(a, 0x4u)) * fieldAt<be<f32>>(b, 0x4u);
    return std::fma(static_cast<f32>(fieldAt<be<f32>>(a, 0x8u)),
                    static_cast<f32>(fieldAt<be<f32>>(b, 0x8u)), x + y);
}

// Angle between two directions, from the length of their cross product and their dot product.
inline f32 angleBetween(const void* a, const void* b) {
    botw::GuestLocal<sead::Vector3f> cross;
    botw::abi::call<void>(0x03c6fc8cu, a, b, cross.ptr());
    const f32 sine = botw::abi::call<f32>(0x03c6fcf0u, cross.ptr());
    return botw::abi::call<f32>(0x04210e90u, sine, dotProduct(a, b));
}

// Scales the vector to length 1 unless it is zero. Returns the length it had.
inline f32 normalize(sead::Vector3f& v) {
    const f32 x = v.x;
    const f32 y = v.y;
    const f32 z = v.z;
    const f32 sq_length = std::fma(z, z, std::fma(x, x, y * y));
    if (!(sq_length > 0.0f))
        return sq_length;
    const f32 inv_length = invSqrt(sq_length);
    v.x = x * inv_length;
    v.y = y * inv_length;
    v.z = z * inv_length;
    return sq_length * inv_length;
}

// Limits a value to [-limit, limit].
inline f32 clampAbs(f32 x, f32 limit) { return x < -limit ? -limit : x > limit ? limit : x; }

// Moves a value towards a goal by a part of the distance, limited to a smallest and a largest step.
inline f32 approach(f32 value, f32 goal, f32 rate, f32 max_step, f32 min_step) {
    const f32 distance = goal - value;
    if (!(std::fabs(distance) > min_step))
        return goal;
    const f32 step = std::fabs(distance) * rate;
    if (step > max_step)
        return value + (distance >= 0.0f ? max_step : -max_step);
    if (step < min_step)
        return value + (distance >= 0.0f ? min_step : -min_step);
    return std::fma(distance, rate, value);
}

// Factor that scales a horizontal vector to length 1; 1 for a vector without length.
inline f32 horizontalScale(f32 x, f32 z) {
    const f32 sq_length = std::fma(x, x, z * z);
    return sq_length > 0.0f ? invSqrt(sq_length) : 1.0f;
}

// Heading (atan2) of a horizontal direction.
inline f32 horizontalAngle(f32 x, f32 z) {
    const f32 scale = horizontalScale(x, z);
    return botw::abi::call<f32>(0x04210e90u, x * scale, z * scale);
}

// The direction an actor faces and the place where it stands, from its matrix.
inline sead::Vector3f actorFront(const void* actor) {
    sead::Vector3f front;
    front.x = fieldAt<be<f32>>(actor, 0x200u);
    front.y = fieldAt<be<f32>>(actor, 0x210u);
    front.z = fieldAt<be<f32>>(actor, 0x220u);
    return front;
}

inline sead::Vector3f actorPosition(const void* actor) {
    sead::Vector3f position;
    position.x = fieldAt<be<f32>>(actor, 0x204u);
    position.y = fieldAt<be<f32>>(actor, 0x214u);
    position.z = fieldAt<be<f32>>(actor, 0x224u);
    return position;
}

inline sead::Vector3f offsetBetween(const sead::Vector3f& from, const sead::Vector3f& to) {
    sead::Vector3f offset;
    offset.x = to.x - from.x;
    offset.y = to.y - from.y;
    offset.z = to.z - from.z;
    return offset;
}

// Drops the height of a direction and scales the rest to length 1 unless it is zero.
inline void flatten(sead::Vector3f& direction) {
    direction.y = 0.0f;
    const f32 scale = horizontalScale(direction.x, direction.z);
    direction.x = direction.x * scale;
    direction.y = direction.y * scale;
    direction.z = direction.z * scale;
}

// Whether the angle between two directions of length 1 is larger than the limit.
inline bool isAngleAbove(const sead::Vector3f& a, const sead::Vector3f& b, f32 limit) {
    const f32 cosine = dotProduct(&a, &b);
    return cosine < botw::abi::call<f32>(0x04210d48u, limit);
}

// The up direction for an actor: against its gravity, or the world's if it has none.
inline sead::Vector3f actorUp(const void* actor) {
    botw::GuestLocal<sead::Vector3f> gravity;
    botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);
    sead::Vector3f up;
    up.x = -gravity->x;
    up.y = -gravity->y;
    up.z = -gravity->z;
    if (normalize(up) < std::numeric_limits<f32>::epsilon())
        up = botw::global_at<sead::Vector3f, 0x10549de8u>();
    return up;
}

// Takes out the part of a direction that points along the normal.
inline void projectOnPlane(sead::Vector3f& direction, const sead::Vector3f& normal) {
    botw::GuestLocal<sead::Vector3f> projected(direction);
    botw::GuestLocal<sead::Vector3f> plane_normal(normal);
    botw::abi::call<void>(0x037cfcc4u, projected.ptr(), projected.ptr(), plane_normal.ptr());
    direction = *projected;
}

// Value of an AI parameter; the object holds a pointer to it.
template <typename T> inline T aiParam(const void* self, u32 offset) {
    return fieldAt<be<T>>(rawPtr(fieldAt<gptr<void>>(self, offset)), 0x0u);
}

// Float to integer like the game's CPU: values out of range become the nearest limit.
inline s32 toS32(f32 x) {
    if (x >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    if (!(x > -2147483648.0f))
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(x);
}

// A time that is picked at random between a limit from the parameters and a multiple of it.
struct RandomTimer {
    void setRange(s32 limit, f32 scale) {
        const s32 scaled = toS32(static_cast<f32>(limit) * scale);
        mMin = std::min(limit, scaled);
        mMax = std::max(limit, scaled);
    }

    void start() {
        u32 time = static_cast<u32>(static_cast<s32>(mMin));
        const u32 max = static_cast<u32>(static_cast<s32>(mMax));
        if (time != max)
            time += randomU32(globalRandom(), max - time);
        mTime = static_cast<f32>(static_cast<s32>(time));
    }

    be<f32> mTime;
    be<s32> mMin;
    be<s32> mMax;
};
BOTW_CHECK_SIZE(RandomTimer, 0xc);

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

// Calls a guest function that takes an object and a name. The name is passed as a SafeString on the
// guest stack.
template <typename R, typename Obj> R aiCallWithName(u32 func, Obj obj, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> name(guest_name);
    return botw::abi::call<R>(func, obj, name.ptr());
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
