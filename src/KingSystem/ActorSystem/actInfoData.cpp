// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actInfoData.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kGetIntAddr = 0x0310ea1cu;
constexpr u32 kGetFloatAddr = 0x0310eac0u;
constexpr u32 kGetVec3IterAddr = 0x0310ebdcu;
constexpr u32 kGetFloatIterAddr = 0x0310edf0u;
constexpr u32 kGetStringAddr = 0x0310f240u;
constexpr u32 kGetBoolAddr = 0x0310f388u;
constexpr u32 kGetStringIterAddr = 0x0310f56cu;
constexpr u32 kGetStringRawIterAddr = 0x0310f56cu;
constexpr u32 kGetIntIterAddr = 0x0310fc74u;
constexpr u32 kGetActorIterAddr = 0x0310e564u;
constexpr u32 kByamlIterCtorAddr = 0x0396bd98u;
constexpr u32 kTryGetIterByKeyAddr = 0x0396c2bcu;
constexpr u32 kTryGetIterByKeyOutAddr = 0x0396c2bcu;
constexpr u32 kTryGetIntByKeyAddr = 0x0396c450u;
#endif

} // namespace

f32 InfoData::getScale(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    f32 default_val = *botw::guest_to_host<be<f32>>(0x10280dc8u);
    return botw::abi::tail_call<f32>(kGetFloatAddr, this, actor,
                                     botw::guest_to_host<const char>(0x10280dccu), default_val, 1);
#else
    (void)actor;
    return 1.0f;
#endif
}

f32 InfoData::getTraverseDist(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    f32 default_val = *botw::guest_to_host<be<f32>>(0x10280dd8u);
    return botw::abi::tail_call<f32>(kGetFloatAddr, this, actor,
                                     botw::guest_to_host<const char>(0x10280ddcu), default_val, 1);
#else
    (void)actor;
    return 0.0f;
#endif
}

s32 InfoData::getInstSize(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<s32>(kGetIntAddr, this, actor,
                                     botw::guest_to_host<const char>(0x10280decu), 0, 0);
#else
    (void)actor;
    return 0;
#endif
}

f32 InfoData::getCursorOffsetY(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    f32 default_val = *botw::guest_to_host<be<f32>>(0x10280dd8u);
    return botw::abi::tail_call<f32>(kGetFloatAddr, this, actor,
                                     botw::guest_to_host<const char>(0x10280e30u), default_val, 0);
#else
    (void)actor;
    return 0.0f;
#endif
}

bool InfoData::hasCapaciterParam(const al::ByamlIter& iter) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> sub_iter;
    botw::abi::call<void>(kByamlIterCtorAddr, sub_iter.ptr());
    if (!botw::abi::call<bool>(kTryGetIterByKeyAddr, &iter, sub_iter.ptr(),
                               botw::guest_to_host<const char>(0x10280e64u))) {
        return false;
    }
    botw::GuestLocal<be<s32>> val(0);
    return botw::abi::call<bool>(kTryGetIntByKeyAddr, sub_iter.ptr(), val.ptr(),
                                 botw::guest_to_host<const char>(0x10280e58u));
#else
    (void)iter;
    return false;
#endif
}

bool InfoData::getYLimitAlgorithm(const char** algorithm, const char* actor) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> default_val(sead::SafeString::fromGuestAddr(0x10280e80u));
    u32 res =
        botw::abi::call<u32>(kGetStringAddr, this, actor,
                             botw::guest_to_host<const char>(0x10280e88u), default_val.ptr(), 1);
    *botw::guest_to_host<be<u32>>(botw::host_to_guest(algorithm)) = res;
    return true;
#else
    (void)algorithm;
    (void)actor;
    return true;
#endif
}

f32 InfoData::getBoundingForTraverse(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    f32 default_val = *botw::guest_to_host<be<f32>>(0x10280dd8u);
    return botw::abi::tail_call<f32>(kGetFloatAddr, this, actor,
                                     botw::guest_to_host<const char>(0x10280e98u), default_val, 0);
#else
    (void)actor;
    return 0.0f;
#endif
}

bool InfoData::isHasFar(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<bool>(kGetBoolAddr, this, actor,
                                      botw::guest_to_host<const char>(0x10280eacu), 0, 0);
#else
    (void)actor;
    return false;
#endif
}

bool InfoData::getDrops(al::ByamlIter* iter, const char* actor) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> actor_iter;
    botw::abi::call<void>(kByamlIterCtorAddr, actor_iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, actor_iter.ptr(), actor, 1))
        return false;
    return botw::abi::call<bool>(kTryGetIterByKeyOutAddr, actor_iter.ptr(), iter,
                                 botw::guest_to_host<const char>(0x10280eb8u));
#else
    (void)iter;
    (void)actor;
    return false;
#endif
}

const char* InfoData::getXLinkUser(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> default_val(sead::SafeString::fromGuestAddr(0x10280efcu));
    return botw::abi::call<const char*>(kGetStringAddr, this, actor,
                                        botw::guest_to_host<const char>(0x10280ef4u),
                                        default_val.ptr(), 1);
#else
    (void)actor;
    return "";
#endif
}

u32 InfoData::getBugMask(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<u32>(kGetIntAddr, this, actor,
                                     botw::guest_to_host<const char>(0x102810a4u), 0, 1);
#else
    (void)actor;
    return 0;
#endif
}

bool InfoData::getAAbbMinMax(const char* actor, sead::Vector3f* min, sead::Vector3f* max,
                             bool log_failure) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor,
                               static_cast<u32>(log_failure))) {
        return false;
    }
    const void* zero_vec = botw::guest_to_host<void>(0x10549dd0u);
    bool ok1 =
        botw::abi::call<bool>(kGetVec3IterAddr, iter.ptr(),
                              botw::guest_to_host<const char>(0x10280df8u), min, zero_vec, 1);
    bool ok2 =
        botw::abi::call<bool>(kGetVec3IterAddr, iter.ptr(),
                              botw::guest_to_host<const char>(0x10280e00u), max, zero_vec, 1);
    return ok1 && ok2;
#else
    (void)actor;
    (void)min;
    (void)max;
    (void)log_failure;
    return false;
#endif
}

f32 InfoData::getAdjustedLookAtOffsetY(const char* actor) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    bool ok = botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1);
    f32 zero = *botw::guest_to_host<be<f32>>(0x10280dd8u);
    if (!ok)
        return zero;
    f32 a = botw::abi::call<f32>(kGetFloatIterAddr, iter.ptr(),
                                 botw::guest_to_host<const char>(0x10280e0cu), 0, zero);
    f32 b = botw::abi::call<f32>(kGetFloatIterAddr, iter.ptr(),
                                 botw::guest_to_host<const char>(0x10280e1cu), 0, zero);
    return a + b;
#else
    (void)actor;
    return 0.0f;
#endif
}

bool InfoData::getSLinkAndELinkUsers(const char* actor, const char** slink,
                                     const char** elink) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    bool ok = botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1);
    if (!ok) {
        u32 empty = 0x10280ee4u;
        *botw::guest_to_host<be<u32>>(botw::host_to_guest(slink)) = empty;
        *botw::guest_to_host<be<u32>>(botw::host_to_guest(elink)) = empty;
        return false;
    }
    botw::GuestLocal<sead::SafeString> def_val(sead::SafeString::fromGuestAddr(0x10280ee4u));
    u32 s = botw::abi::call<u32>(kGetStringIterAddr, iter.ptr(),
                                 botw::guest_to_host<const char>(0x10280edcu), def_val.ptr(), 1);
    *botw::guest_to_host<be<u32>>(botw::host_to_guest(slink)) = s;
    u32 e = botw::abi::call<u32>(kGetStringIterAddr, iter.ptr(),
                                 botw::guest_to_host<const char>(0x10280eecu), def_val.ptr(), 1);
    *botw::guest_to_host<be<u32>>(botw::host_to_guest(elink)) = e;
    return true;
#else
    (void)actor;
    (void)slink;
    (void)elink;
    return false;
#endif
}

bool InfoData::getVariationMatAnim(const char* actor, const char** name, f32* frame) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1))
        return false;
    u32 n = botw::abi::call<u32>(kGetStringRawIterAddr, iter.ptr(),
                                 botw::guest_to_host<const char>(0x10281108u),
                                 botw::guest_to_host<void>(0x10549fecu), 0);
    *botw::guest_to_host<be<u32>>(botw::host_to_guest(name)) = n;
    s32 f = botw::abi::call<s32>(kGetIntIterAddr, iter.ptr(),
                                 botw::guest_to_host<const char>(0x102810f0u), 0, 0);
    *botw::guest_to_host<be<f32>>(botw::host_to_guest(frame)) = static_cast<f32>(f);
    return *botw::guest_to_host<const u8>(n) != 0;
#else
    (void)actor;
    (void)name;
    (void)frame;
    return false;
#endif
}

BOTW_EXPORT(0x0310eb98, &InfoData::getScale);
BOTW_EXPORT(0x0310ebb0, &InfoData::getTraverseDist);
BOTW_EXPORT(0x0310ebc8, &InfoData::getInstSize);
BOTW_EXPORT(0x0310ec64, &InfoData::getAAbbMinMax);
BOTW_EXPORT(0x0310ee60, &InfoData::getAdjustedLookAtOffsetY);
BOTW_EXPORT(0x0310ef54, &InfoData::getCursorOffsetY);
BOTW_EXPORT(0x0310eff8, &InfoData::hasCapaciterParam);
BOTW_EXPORT(0x0310f310, &InfoData::getYLimitAlgorithm);
BOTW_EXPORT(0x0310f370, &InfoData::getBoundingForTraverse);
BOTW_EXPORT(0x0310f418, &InfoData::isHasFar);
BOTW_EXPORT(0x0310f42c, &InfoData::getDrops);
BOTW_EXPORT(0x0310f678, &InfoData::getSLinkAndELinkUsers);
BOTW_EXPORT(0x0310f770, &InfoData::getXLinkUser);
BOTW_EXPORT(0x03110a00, &InfoData::getBugMask);
BOTW_EXPORT(0x03110cb4, &InfoData::getVariationMatAnim);

} // namespace ksys::act
