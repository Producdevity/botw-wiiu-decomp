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
        auto* raw = botw::abi::call<u8*>(kOperatorNewArrayHeapAddr,
                                         cookie_size + 512u * sizeof(DebugEntry), debug_heap, 4u);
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
        mHashesBytes = mHashesIter->mData;
        botw::GuestLocal<gptr<const u8>> arr_iter;
        botw::abi::call<void>(kByamlArrayIterCtorAddr, arr_iter.ptr(),
                              mHashesIter->mRootNode.get());
        mHashes = botw::abi::call<const u32*>(kByamlArrayIterGetDataTableAddr, arr_iter.ptr());
    }

    if (botw::abi::call<bool>(kTryGetIterByKeyAddr, mRootIter.get(), mActorsIter.get(),
                              botw::guest_rodata_cstr("Actors"))) {
        mActorsBytes = mActorsIter->mData;
        botw::GuestLocal<gptr<const u8>> arr_iter;
        botw::abi::call<void>(kByamlArrayIterCtorAddr, arr_iter.ptr(),
                              mActorsIter->mRootNode.get());
        mActorOffsets =
            botw::abi::call<const u32*>(kByamlArrayIterGetDataTableAddr, arr_iter.ptr());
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
                               botw::guest_rodata_cstr("homeArea"))) {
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
                               botw::guest_rodata_cstr("locators"))) {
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
                              botw::guest_rodata_cstr("pos_x"));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.pos.y,
                              botw::guest_rodata_cstr("pos_y"));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.pos.z,
                              botw::guest_rodata_cstr("pos_z"));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.rot.x,
                              botw::guest_rodata_cstr("rot_x"));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.rot.y,
                              botw::guest_rodata_cstr("rot_y"));
        botw::abi::call<bool>(kTryGetFloatByKeyAddr, entry.ptr(), &loc.rot.z,
                              botw::guest_rodata_cstr("rot_z"));
        botw::abi::call<bool>(kTryGetStringByKeyAddr, entry.ptr(), type_str.ptr(),
                              botw::guest_rodata_cstr("type"));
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
BOTW_EXPORT(0x031101d4, &InfoData::getHomeAreas);
BOTW_EXPORT(0x03110a00, &InfoData::getBugMask);
BOTW_EXPORT(0x03110cb4, &InfoData::getVariationMatAnim);

} // namespace ksys::act
