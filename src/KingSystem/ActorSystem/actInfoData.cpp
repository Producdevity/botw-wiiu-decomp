// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Utils/Byaml/ByamlHashIter.h"
#include "KingSystem/Utils/Byaml/ByamlLocal.h"
#include "codec/seadHashCRC32.h"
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
constexpr u32 kByamlIterDataCtorAddr = 0x0396bdd8u;
constexpr u32 kByamlGetKeyIndexAddr = 0x0396bff0u;
constexpr u32 kTryGetIterByKeyAddr = 0x0396c2bcu;
constexpr u32 kTryGetIterByKeyOutAddr = 0x0396c2bcu;
constexpr u32 kTryGetStringByKeyAddr = 0x0396c384u;
constexpr u32 kTryGetIntByKeyAddr = 0x0396c450u;
constexpr u32 kTryGetFloatByKeyAddr = 0x0396c600u;
constexpr u32 kTryGetIterByIndexAddr = 0x0396c904u;
constexpr u32 kTryGetIntByIndexAddr = 0x0396cc68u;
constexpr u32 kByamlGetSizeAddr = 0x0396ce3cu;
constexpr u32 kByamlArrayIterCtorAddr = 0x0396d0ecu;
constexpr u32 kByamlArrayIterGetDataTableAddr = 0x0396d14cu;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kOperatorNewArrayHeapAddr = 0x0308e5b4u;
constexpr u32 kConstructArrayAddr = 0x0420cb94u;
constexpr u32 kDebugEntryCtorAddr = 0x031120d8u;
constexpr u32 kLogFailureAddr = 0x0310e370u;
constexpr u32 kGetModelResourceAddr = 0x03126240u;
constexpr u32 kModelResourceDividePtr = 0x1046caa8u;
constexpr u32 kGetLocatorTypeFromStrAddr = 0x0377e250u;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

[[maybe_unused]] bool safeStringStartsWith(const sead::SafeString& str, const char* prefix) {
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    if (static_cast<u8>(prefix[0]) == nul)
        return true;
    const char* s = str.cstr();
    for (u32 i = 0;; ++i) {
        const u8 pc = static_cast<u8>(prefix[i]);
        if (pc == nul)
            return true;
        if (static_cast<u8>(s[i]) != pc)
            return false;
    }
}

[[maybe_unused]] void bufferedStringCopy(sead::BufferedSafeString& dst,
                                         const sead::SafeString& src) {
    const u32 dst_raw = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_raw = src.mStringTop.raw();
    if (dst_raw == src_raw)
        return;

    src.callAssureTermination();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    const char* p = src.cstr();
    s32 len = 0;
    if (static_cast<u8>(p[0]) != nul) {
        for (;;) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (static_cast<u8>(p[len]) == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
    botw::abi::call<void>(kOSBlockMoveAddr, botw::guest_to_host<char>(dst_raw),
                          botw::guest_to_host<const char>(src_raw), static_cast<u32>(len), 0u);
    *botw::guest_to_host<char>(dst_raw + static_cast<u32>(len)) = static_cast<char>(nul);
}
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

void InfoData::init(u8* data, sead::Heap* heap, sead::Heap* debug_heap) {
#if BOTW_GUEST_LAYOUT
    auto* root = botw::abi::call<al::ByamlIter*>(kOperatorNewHeapAddr, 8u, heap, 4u);
    if (root)
        root = botw::abi::call<al::ByamlIter*>(kByamlIterDataCtorAddr, root, data);
    mRootIter = root;

    auto* hashes = botw::abi::call<al::ByamlIter*>(kOperatorNewHeapAddr, 8u, heap, 4u);
    if (hashes)
        hashes = botw::abi::call<al::ByamlIter*>(kByamlIterCtorAddr, hashes);
    mHashesIter = hashes;

    auto* actors = botw::abi::call<al::ByamlIter*>(kOperatorNewHeapAddr, 8u, heap, 4u);
    if (actors)
        actors = botw::abi::call<al::ByamlIter*>(kByamlIterCtorAddr, actors);
    mActorsIter = actors;

    if (debug_heap) {
        const u32 cookie_size = *botw::guest_to_host<be<u32>>(0x104809b8u);
        const u32 alloc_size = cookie_size + 512u * static_cast<u32>(sizeof(DebugEntry));
        auto* raw = botw::abi::call<u8*>(kOperatorNewArrayHeapAddr, alloc_size, debug_heap, 4u);
        DebugEntry* entries = nullptr;
        if (raw) {
            entries = botw::abi::call<DebugEntry*>(kConstructArrayAddr, raw + cookie_size, 512u,
                                                   static_cast<u32>(sizeof(DebugEntry)),
                                                   kDebugEntryCtorAddr, 0u);
        }
        mDebugEntries = entries;
        for (s32 i = 0; i < 512; ++i)
            mDebugEntries[i].used = 0;
    } else {
        mDebugEntries = nullptr;
    }

    if (botw::abi::call<bool>(kTryGetIterByKeyAddr, mRootIter.get(), mHashesIter.get(),
                              botw::guest_rodata_cstr("Hashes"))) {
        mHashesBytes = mHashesIter->getData();
        botw::GuestLocal<gptr<const u8>> arr_iter;
        botw::abi::call<void>(kByamlArrayIterCtorAddr, arr_iter.ptr(), mHashesIter->getRootNode());
        mHashes = botw::abi::call<const be<u32>*>(kByamlArrayIterGetDataTableAddr, arr_iter.ptr());
    }

    if (botw::abi::call<bool>(kTryGetIterByKeyAddr, mRootIter.get(), mActorsIter.get(),
                              botw::guest_rodata_cstr("Actors"))) {
        mActorsBytes = mActorsIter->getData();
        botw::GuestLocal<gptr<const u8>> arr_iter;
        botw::abi::call<void>(kByamlArrayIterCtorAddr, arr_iter.ptr(), mActorsIter->getRootNode());
        mActorOffsets =
            botw::abi::call<const be<u32>*>(kByamlArrayIterGetDataTableAddr, arr_iter.ptr());
    }

    mNumActors = botw::abi::call<s32>(kByamlGetSizeAddr, mActorsIter.get());
    mDebugEntryCount = 0;
    mDebugHeap = debug_heap;
    mTagsIdx = botw::abi::call<s32>(kByamlGetKeyIndexAddr, mRootIter.get(),
                                    botw::guest_rodata_cstr("tags"));
    mProfileIdx = botw::abi::call<s32>(kByamlGetKeyIndexAddr, mRootIter.get(),
                                       botw::guest_rodata_cstr("profile"));
    mInvalidWeathersIdx = botw::abi::call<s32>(kByamlGetKeyIndexAddr, mRootIter.get(),
                                               botw::guest_rodata_cstr("invalidWeathers"));
    mInvalidTimesIdx = botw::abi::call<s32>(kByamlGetKeyIndexAddr, mRootIter.get(),
                                            botw::guest_rodata_cstr("invalidTimes"));
    mNameIdx = botw::abi::call<s32>(kByamlGetKeyIndexAddr, mRootIter.get(),
                                    botw::guest_rodata_cstr("name"));
    mSystemSameGroupActorNameIdx =
        botw::abi::call<s32>(kByamlGetKeyIndexAddr, mRootIter.get(),
                             botw::guest_rodata_cstr("systemSameGroupActorName"));
#else
    (void)data;
    (void)heap;
    (void)debug_heap;
#endif
}

s32 InfoData::getTerrainTextures(const char* actor, u8* out_textures) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1))
        return 0;

    botw::GuestLocal<al::ByamlIter> tex_iter;
    botw::abi::call<void>(kByamlIterCtorAddr, tex_iter.ptr());
    if (!botw::abi::call<bool>(kTryGetIterByKeyAddr, iter.ptr(), tex_iter.ptr(),
                               botw::guest_rodata_cstr("terrainTextures"))) {
        return 0;
    }

    s32 count = 0;
    for (s32 i = 0; i < botw::abi::call<s32>(kByamlGetSizeAddr, tex_iter.ptr()); ++i) {
        botw::GuestLocal<be<u32>> packed(0u);
        botw::abi::call<bool>(kTryGetIntByIndexAddr, tex_iter.ptr(), packed.ptr(), i);
        const u32 word = static_cast<u32>(*packed);
        for (u32 shift = 0; shift < 32u; shift += 8u) {
            const u8 byte = static_cast<u8>((word >> shift) & 0xffu);
            if (byte == 0xffu)
                continue;
            const u32 idx = static_cast<u32>(count);
            ++count;
            if (idx < 32u)
                out_textures[idx] = byte;
            else
                out_textures[0] = byte;
        }
    }
    return count;
#else
    (void)actor;
    (void)out_textures;
    return 0;
#endif
}

void InfoData::getModelInfo(const char* actor, ModelInfo& info) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1)) {
        botw::GuestLocal<sead::SafeString> ss_actor(actor);
        botw::abi::call<bool>(kLogFailureAddr, this, ss_actor.ptr());
        info.bfres = nullptr;
        return;
    }

    const f32 one = *botw::guest_to_host<be<f32>>(0x10280dc8u);
    const f32 zero = *botw::guest_to_host<be<f32>>(0x10280dd8u);
    auto get_float = [&](be<f32>* out, const char* key, f32 def) {
        if (!botw::abi::call<bool>(kTryGetFloatByKeyAddr, iter.ptr(), out,
                                   botw::guest_rodata_cstr(key))) {
            *out = def;
        }
    };

    get_float(&info.baseScale.x, "baseScaleX", one);
    get_float(&info.baseScale.y, "baseScaleY", one);
    get_float(&info.baseScale.z, "baseScaleZ", one);
    get_float(&info.addColor.r, "addColorR", zero);
    get_float(&info.addColor.g, "addColorG", zero);
    get_float(&info.addColor.b, "addColorB", zero);
    get_float(&info.addColor.a, "addColorA", zero);
    get_float(&info.mulColor.r, "mulColorR", one);
    get_float(&info.mulColor.g, "mulColorG", one);
    get_float(&info.mulColor.b, "mulColorB", one);
    get_float(&info.mulColor.a, "mulColorA", one);

    if (!botw::abi::call<bool>(kTryGetStringByKeyAddr, iter.ptr(), &info.bfres,
                               botw::guest_rodata_cstr("bfres"))) {
        info.bfres = nullptr;
    }
    if (!botw::abi::call<bool>(kTryGetStringByKeyAddr, iter.ptr(), &info.mainModel,
                               botw::guest_rodata_cstr("mainModel"))) {
        info.mainModel = nullptr;
    }

    if (!info.bfres)
        return;

    if (info.mainModel) {
        void* mrd = botw::guest_to_host<gptr<void>>(kModelResourceDividePtr)->get();
        botw::GuestLocal<sead::SafeString> ss_bfres(info.bfres.get());
        botw::GuestLocal<sead::SafeString> ss_main(info.mainModel.get());
        const char* divided =
            botw::abi::call<const char*>(kGetModelResourceAddr, mrd, ss_bfres.ptr(), ss_main.ptr());
        if (divided)
            info.bfres = divided;
    }

    if (!info.bfres)
        return;

    botw::GuestLocal<sead::SafeString> ss_bfres(info.bfres.get());
    botw::GuestLocal<sead::SafeString> ss_dummy(botw::guest_rodata_cstr("dammy_data"));
    ss_bfres->callAssureTermination();
    ss_bfres->callAssureTermination();
    ss_dummy->callAssureTermination();
    const char* lhs = ss_bfres->cstr();
    const char* rhs = ss_dummy->cstr();
    bool equal = (lhs == rhs);
    if (!equal) {
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        for (u32 i = 0; i <= 0x80000u; ++i) {
            const u8 a = static_cast<u8>(lhs[i]);
            const u8 b = static_cast<u8>(rhs[i]);
            if (a != b)
                break;
            if (a == nul) {
                equal = true;
                break;
            }
        }
    }
    if (equal) {
        info.bfres = nullptr;
        info.mainModel = nullptr;
    }
#else
    (void)actor;
    (void)info;
#endif
}

void InfoData::getHomeAreas(const char* actor, gptr<const char>* out_areas) const {
#if BOTW_GUEST_LAYOUT
    const gptr<const char> empty_str = gptr<const char>::from_raw(0x10281044u);
    for (s32 i = 0; i < 3; ++i)
        out_areas[i] = empty_str;

    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1))
        return;

    botw::GuestLocal<al::ByamlIter> areas_iter;
    botw::abi::call<void>(kByamlIterCtorAddr, areas_iter.ptr());
    if (!botw::abi::call<bool>(kTryGetIterByKeyAddr, iter.ptr(), areas_iter.ptr(),
                               botw::guest_to_host<const char>(0x10281050u))) {
        return;
    }

    const s32 size = botw::abi::call<s32>(kByamlGetSizeAddr, areas_iter.ptr());
    for (s32 i = 0; i < size && i < 3; ++i) {
        botw::GuestLocal<al::ByamlIter> entry;
        botw::abi::call<void>(kByamlIterCtorAddr, entry.ptr());
        if (botw::abi::call<bool>(kTryGetIterByIndexAddr, areas_iter.ptr(), entry.ptr(), i)) {
            botw::abi::call<bool>(kTryGetStringByKeyAddr, entry.ptr(), &out_areas[i],
                                  botw::guest_rodata_cstr("name"));
        }
    }
#else
    (void)actor;
    (void)out_areas;
#endif
}

void InfoData::getLocators(const char* actor, Locators& info) const {
#if BOTW_GUEST_LAYOUT
    info.num = 0;

    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (!botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1))
        return;

    botw::GuestLocal<al::ByamlIter> loc_iter;
    botw::abi::call<void>(kByamlIterCtorAddr, loc_iter.ptr());
    if (!botw::abi::call<bool>(kTryGetIterByKeyAddr, iter.ptr(), loc_iter.ptr(),
                               botw::guest_to_host<const char>(0x10281098u))) {
        return;
    }

    info.num = botw::abi::call<s32>(kByamlGetSizeAddr, loc_iter.ptr());
    const f32 deg2rad = *botw::guest_to_host<be<f32>>(0x1028105cu);
    for (s32 i = 0; i < static_cast<s32>(info.num); ++i) {
        botw::GuestLocal<al::ByamlIter> entry;
        botw::abi::call<void>(kByamlIterCtorAddr, entry.ptr());
        if (!botw::abi::call<bool>(kTryGetIterByIndexAddr, loc_iter.ptr(), entry.ptr(), i))
            continue;

        Locator& loc = (static_cast<u32>(i) < 8u) ? info.locators[i] : info.locators[0];
        botw::GuestLocal<gptr<const char>> type_str(nullptr);
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.pos.x,
                              botw::guest_to_host<const char>(0x10281060u));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.pos.y,
                              botw::guest_to_host<const char>(0x10281068u));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.pos.z,
                              botw::guest_to_host<const char>(0x10281070u));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.rot.x,
                              botw::guest_to_host<const char>(0x10281078u));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.rot.y,
                              botw::guest_to_host<const char>(0x10281080u));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.rot.z,
                              botw::guest_to_host<const char>(0x10281088u));
        botw::abi::call<bool>(kTryGetStringByKeyAddr, entry.ptr(), type_str.ptr(),
                              botw::guest_to_host<const char>(0x10281090u));
        if (*type_str) {
            botw::GuestLocal<sead::SafeString> ss_type(type_str->get());
            loc.type = botw::abi::call<s32>(kGetLocatorTypeFromStrAddr, ss_type.ptr());
        } else {
            loc.type = -1;
        }
        loc.rot.x = static_cast<f32>(loc.rot.x) * deg2rad;
        loc.rot.y = static_cast<f32>(loc.rot.y) * deg2rad;
        loc.rot.z = static_cast<f32>(loc.rot.z) * deg2rad;
    }
#else
    (void)actor;
    (void)info;
#endif
}

bool InfoData::getActorIter(al::ByamlIter* iter, const char* actor, bool log_failure) const {
    const u32 hash = sead::HashCRC32::calcStringHash(actor);
    s32 lower = 0;
    s32 upper = mNumActors;
    while (lower < upper) {
        const s32 middle = (lower + upper) / 2;
        const u32 candidate = mHashes[middle];
        if (candidate > hash) {
            upper = middle;
        } else if (candidate < hash) {
            lower = middle + 1;
        } else {
            botw::GuestLocal<al::ByamlIter> actor_iter(
                mActorsBytes, al::offsetByamlPtr<u8>(mActorsBytes, mActorOffsets[middle]));
            *iter = *actor_iter;
            return true;
        }
    }
    if (log_failure) {
        botw::GuestLocal<sead::SafeString> name(actor);
        logFailure(*name);
    }
    return false;
}

bool InfoData::hasTag(const al::ByamlIter& iter, u32 tag) const {
    al::ByamlData data;
    if (!al::ByamlHashIter(iter.getRootNode()).getDataByKey(&data, mTagsIdx))
        return false;
    const al::ByamlIter tags(iter.getData(),
                             al::offsetByamlPtr<u8>(iter.getData(), data.getValue()));
    if (!tags.isValid())
        return false;

    // The tags are sorted by their hash.
    const al::ByamlHashPair* pairs = al::ByamlHashIter(tags.getRootNode()).getPairTable();
    s32 lower = 0;
    s32 upper = tags.getSize();
    while (lower < upper) {
        const s32 middle = (lower + upper) / 2;
        const auto* pair =
            al::offsetByamlPtr<al::ByamlHashPair>(pairs, static_cast<u32>(middle) * 8u);
        if (!pair)
            return false;
        data.set(pair);
        be<u32> value;
        if (!tags.tryConvertUInt(&value, &data))
            return false;
        if (value > tag)
            upper = middle;
        else if (value < tag)
            lower = middle + 1;
        else
            return true;
    }
    return false;
}

void InvalidConditions::NameList::add(const sead::SafeString& name) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cAssignVtableOffset = 0x14;
    const u32 index = mSize;
    const sead::SafeString* entry = &mNames[index < cMaxNames ? index : 0];
    const auto* vtable = static_cast<const u8*>(static_cast<const void*>(entry->mVtable));
    botw::abi::call<void>(*reinterpret_cast<const be<u32>*>(vtable + cAssignVtableOffset), entry,
                          &name);
    mSize += 1;
#else
    (void)name;
#endif
}

void InvalidConditions::addTime(const sead::SafeString& name) { mTimes.add(name); }

void InvalidConditions::addWeather(const sead::SafeString& name) { mWeathers.add(name); }

bool InvalidConditions::isInvalidAt(const sead::Vector3f& position) const {
    constexpr u32 cIsInvalidTimeAddr = 0x03110f90u;
    constexpr u32 cIsInvalidWeatherAddr = 0x031113d4u;
    return botw::abi::call<u32>(cIsInvalidTimeAddr, this, &position) != 0 ||
           botw::abi::call<u32>(cIsInvalidWeatherAddr, this, &position) != 0;
}

void InfoData::getInvalidConditions(const char* actor, InvalidConditions* conditions) const {
    botw::GuestLocal<al::ByamlIter> iter;
    if (!getActorIter(iter.ptr(), actor, true))
        return;
    const al::ByamlHashIter values(iter->getRootNode());

    const auto forEachString = [&](s32 key, const auto& add) {
        al::ByamlData data;
        if (!values.getDataByKey(&data, key))
            return;
        const al::ByamlIter list(iter->getData(),
                                 al::offsetByamlPtr<u8>(iter->getData(), data.getValue()));
        const s32 size = list.getSize();
        for (s32 i = 0; i < size; ++i) {
            gptr<const char> string = nullptr;
            if (!list.tryGetStringByIndex(reinterpret_cast<const char**>(&string), i))
                continue;
            botw::GuestLocal<sead::SafeString> name(static_cast<const char*>(string));
            add(*name);
        }
    };
    forEachString(mInvalidTimesIdx,
                  [&](const sead::SafeString& name) { conditions->addTime(name); });
    forEachString(mInvalidWeathersIdx,
                  [&](const sead::SafeString& name) { conditions->addWeather(name); });
}

bool InfoData::logFailure(const sead::SafeString& actor) const {
#if BOTW_GUEST_LAYOUT
    if (!botw::abi::call<bool>(0x0310e2e8u, this))
        return false;

    if (safeStringStartsWith(actor, botw::guest_rodata_cstr("MergedGrudge")))
        return false;
    if (safeStringStartsWith(actor, botw::guest_rodata_cstr("Armor_50")))
        return false;

    botw::GuestLocal<sead::SafeString> demo_check(
        botw::guest_rodata_cstr("Weapon_Sword_DemoCheck"));
    actor.callAssureTermination();
    actor.callAssureTermination();
    const char* lhs = actor.cstr();
    demo_check->callAssureTermination();
    const char* rhs = demo_check->cstr();
    if (lhs == rhs)
        return false;

    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    const char* a = actor.cstr();
    const char* b = demo_check->cstr();
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return true;
        if (ca == nul)
            return false;
    }
    return true;
#else
    (void)actor;
    return false;
#endif
}

void InfoData::getRecipeInfo(const char* actor, RecipeInfo& info) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<al::ByamlIter> iter;
    botw::abi::call<void>(kByamlIterCtorAddr, iter.ptr());
    if (botw::abi::call<bool>(kGetActorIterAddr, this, iter.ptr(), actor, 1)) {
        info.num = botw::abi::call<s32>(kGetIntIterAddr, iter.ptr(),
                                        botw::guest_rodata_cstr("normal0StuffNum"), 0, 1);
        static constexpr const char* kNameKeys[3] = {
            "normal0ItemName01",
            "normal0ItemName02",
            "normal0ItemName03",
        };
        static constexpr const char* kNumKeys[3] = {
            "normal0ItemNum01",
            "normal0ItemNum02",
            "normal0ItemNum03",
        };
        for (s32 i = 0; i < 3; ++i) {
            botw::GuestLocal<sead::SafeString> def_str(
                sead::SafeString::fromGuestAddr(0x10280fb8u));
            const char* name_cstr = botw::abi::call<const char*>(
                kGetStringIterAddr, iter.ptr(), botw::guest_rodata_cstr(kNameKeys[i]),
                def_str.ptr(), 1);
            botw::GuestLocal<sead::SafeString> src(name_cstr);
            bufferedStringCopy(info.items[i].name, *src);
            info.items[i].count = botw::abi::call<s32>(kGetIntIterAddr, iter.ptr(),
                                                       botw::guest_rodata_cstr(kNumKeys[i]), 0, 1);
        }
    } else {
        info.num = 0;
        const auto* empty_str = botw::guest_to_host<const sead::SafeString>(0x10549fecu);
        empty_str->callAssureTermination();
        const u32 empty_raw = empty_str->mStringTop.raw();
        for (s32 i = 0; i < 3; ++i) {
            if (i > 0)
                empty_str->callAssureTermination();
            const u32 dst_raw = info.items[i].name.mStringTop.raw();
            if (dst_raw != empty_raw) {
                empty_str->callAssureTermination();
                const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
                const char* empty_cstr = botw::guest_to_host<const char>(empty_raw);
                s32 len = 0;
                if (static_cast<u8>(empty_cstr[0]) != nul) {
                    for (;;) {
                        ++len;
                        if (len > 0x80000) {
                            len = 0;
                            break;
                        }
                        if (static_cast<u8>(empty_cstr[len]) == nul)
                            break;
                    }
                }
                const s32 buf_size = static_cast<s32>(info.items[i].name.mBufferSize);
                if (len >= buf_size)
                    len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
                botw::abi::call<void>(kOSBlockMoveAddr, botw::guest_to_host<char>(dst_raw),
                                      botw::guest_to_host<const char>(empty_raw),
                                      static_cast<u32>(len), 0u);
                *botw::guest_to_host<char>(dst_raw + static_cast<u32>(len)) =
                    static_cast<char>(nul);
            }
            info.items[i].count = 0;
        }
    }
#else
    (void)actor;
    (void)info;
#endif
}

BOTW_EXPORT(0x0310e064, &InfoData::init);
BOTW_EXPORT(0x0310e370, &InfoData::logFailure);
BOTW_EXPORT(0x0310e564, &InfoData::getActorIter);
BOTW_EXPORT(0x0310e678, &InfoData::hasTag);
BOTW_EXPORT(0x0311070c, &InvalidConditions::addTime);
BOTW_EXPORT(0x03110768, &InvalidConditions::addWeather);
BOTW_EXPORT(0x031107c4, &InfoData::getInvalidConditions);
BOTW_EXPORT(0x03111590, &InvalidConditions::isInvalidAt);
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
BOTW_EXPORT(0x0310f7b8, &InfoData::getTerrainTextures);
BOTW_EXPORT(0x0310f8e4, &InfoData::getModelInfo);
BOTW_EXPORT(0x0310fccc, &InfoData::getRecipeInfo);
BOTW_EXPORT(0x031101d4, &InfoData::getHomeAreas);
BOTW_EXPORT(0x03110328, &InfoData::getLocators);
BOTW_EXPORT(0x03110a00, &InfoData::getBugMask);
BOTW_EXPORT(0x03110cb4, &InfoData::getVariationMatAnim);

} // namespace ksys::act
