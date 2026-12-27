// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/World/worldManager.h"

#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldSkyMgr.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

#include <array>
#include <bit>
#include <cstring>

namespace ksys::world {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kOperatorNew = 0x0308e578u;
static constexpr u32 kParamIOCtor = 0x03ad3140u;
static constexpr u32 kResHandleCtor = 0x037e5ec0u;
static constexpr u32 kLoadRequestCtorArgs = 0x037e5cd4u;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
static constexpr u32 kBufferedSafeStringAppend = 0x030b0f34u;
static constexpr u32 kResHandleLoad = 0x037e6210u;
static constexpr u32 kJobQueueClear = 0x030df838u;
static constexpr u32 kJobQueueEnque = 0x030df7e8u;
static constexpr u32 kWorkerMgrPushJobQueue = 0x030cb7dcu;
static constexpr u32 kGetFocusNode = 0x03191b70u;
static constexpr u32 kCalcZoneIdx = 0x036728c0u;
static constexpr u32 kGetPlayerActorLink = 0x0314fbe4u;
static constexpr u32 kGetActorPos = 0x030e3b74u;
static constexpr u32 kActorLinkDtor = 0x031f9d70u;
static constexpr u32 kFormatFixedSafeString128 = 0x0367b1ecu;
static constexpr u32 kConstructEmptyFixedSafeString64 = 0x0367bb98u;
static constexpr u32 kConstructShortNameHolder = 0x0367b864u;
static constexpr u32 kDestroyShortNameHolder = 0x0367acb8u;
static constexpr u32 kSafeArrayAt11x16 = 0x0367be2cu;
static constexpr u32 kColor4fCtor = 0x0367af60u;
static constexpr u32 kParamInitF32 = 0x0367b4b8u;
static constexpr u32 kParamInitS32 = 0x0367b424u;
static constexpr u32 kParamInitBool = 0x0367b3a4u;
static constexpr u32 kParamInitColor = 0x0367b54cu;
static constexpr u32 kParamInitFixedStr = 0x0367b5f8u;
static constexpr u32 kLoadDungeonEnv = 0x0367be5cu;
static constexpr u32 kApplyResParamArchive = 0x03ad3984u;
static constexpr u32 kGetStageName = 0x0338c614u;
static constexpr u32 kMemMove = 0x0434bff8u;
static constexpr u32 kTimeMgrInit = 0x03661870u;
static constexpr u32 kSkyMgrReset = 0x0364f324u;
static constexpr u32 kMgr4Init = 0x0365cd68u;
static constexpr u32 kMgr3Init = 0x03669dbcu;
static constexpr u32 kEnvMgrInit = 0x0363d104u;
static constexpr u32 kMgr7Init = 0x0363b05cu;
static constexpr u32 kStageInitHelper1 = 0x03673300u;
static constexpr u32 kStageInitHelper2 = 0x03673b60u;
static constexpr u32 kStageInitHelper3 = 0x03673bdcu;

static constexpr u32 kGlobalFocusMgr = 0x1046cf88u;
static constexpr u32 kGlobalPlayerMgr = 0x1046cd00u;
static constexpr u32 kGlobalWorldMgr = 0x1047be88u;
static constexpr u32 kRttiGuard = 0x10485eecu;
static constexpr u32 kRttiType = 0x104868ecu;
static constexpr u32 kRttiName = 0x10302c20u;
static constexpr u32 kSafeStringVtable = 0x10263910u;
static constexpr u32 kNullCharAddr = 0x10263a00u;

static constexpr u32 kEmptyStr = 0x10303482u;
static constexpr u32 kFloatMeta = 0x1030349cu;
static constexpr u32 kIntMeta = 0x103035e4u;
static constexpr u32 kBoolMeta = 0x1030372cu;

static constexpr u32 kPresetStride = 0x310u;
static constexpr u32 kPresetObjOffset = 0x210u;

struct ResLoadRequestBuf {
    u8 data[0x48];
};

struct StageLoadRequestBuf {
    u8 data[0x50];
};

struct ActorLinkBuf {
    u8 flag0;
    u8 pad1[3];
    be<u32> handle;
    u8 flag8;
    u8 pad9[3];
};

inline u32 readRawU32(u32 guest_addr) {
    return static_cast<u32>(*botw::guest_to_host<const be<u32>>(guest_addr));
}

inline void writeRawU32(u8* dst, u32 val) { *reinterpret_cast<be<u32>*>(dst) = val; }

inline void ensureParamIORtti() {
    if (static_cast<u32>(botw::global_at<be<u32>, kRttiGuard>()) == 0u) {
        botw::global_at<be<u32>, kRttiGuard>() = 1u;
        botw::global_at<be<u32>, kRttiType>() = kRttiName;
    }
}

inline void initSafeString(sead::SafeString& ss, u32 str_addr) {
    ss.mStringTop = gptr<const char>::from_raw(str_addr);
    ss.mVtable = gptr<const void>::from_raw(kSafeStringVtable);
}

inline void assureTermination(sead::SafeString* ss) {
    const u32 fn = *botw::guest_to_host<const be<u32>>(ss->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn, ss);
}

inline u8* presetElem(Manager* self, u32 idx) {
    const u32 count = static_cast<u32>(static_cast<s32>(self->mPresetCount));
    u8* base = self->mPresets.get();
    return (idx < count) ? (base + idx * kPresetStride) : base;
}

inline u32 presetObjGuestAddr(const Manager* self, u32 idx) {
    const u32 count = static_cast<u32>(static_cast<s32>(self->mPresetCount));
    const u32 base = self->mPresets.raw();
    return (idx < count) ? (base + idx * kPresetStride + kPresetObjOffset)
                         : (base + kPresetObjOffset);
}

inline u32 mgrAddrAt(const Manager* mgr, u32 idx) {
    const u32 count = static_cast<u32>(static_cast<s32>(mgr->mMgrs.mPtrNum));
    if (idx < count)
        return mgr->mMgrs.mPtrs[static_cast<ptrdiff_t>(idx)].raw();
    return 0u;
}

void initListNode(u8* param, u32 name_addr, u32 label_addr, u32 meta_addr,
                  agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> name;
    botw::GuestLocal<sead::SafeString> label;
    botw::GuestLocal<sead::SafeString> meta;
    initSafeString(*name, name_addr);
    initSafeString(*label, label_addr);
    initSafeString(*meta, meta_addr);
    reinterpret_cast<agl::utl::ParameterBase*>(param)->initializeListNodeImpl(
        name.ptr(), label.ptr(), meta.ptr(), obj);
}

void initPresetS32Inline(Manager* self, u32 idx, u32 offset, s32 value, u32 name_addr,
                         u32 label_addr, u32 meta_addr) {
    u8* elem = presetElem(self, idx);
    auto* obj =
        reinterpret_cast<agl::utl::IParameterObj*>(presetElem(self, idx) + kPresetObjOffset);
    initListNode(elem + offset, name_addr, label_addr, meta_addr, obj);
    *reinterpret_cast<be<s32>*>(elem + offset + 0x0cu) = value;
}

void initPresetBoolInline(Manager* self, u32 idx, u32 offset, u8 value, u32 name_addr,
                          u32 label_addr, u32 meta_addr) {
    u8* elem = presetElem(self, idx);
    auto* obj =
        reinterpret_cast<agl::utl::IParameterObj*>(presetElem(self, idx) + kPresetObjOffset);
    initListNode(elem + offset, name_addr, label_addr, meta_addr, obj);
    elem[offset + 0x0cu] = value;
}

void initPresetF32Inline(Manager* self, u32 idx, u32 offset, u32 raw_bits, u32 name_addr,
                         u32 label_addr, u32 meta_addr) {
    u8* elem = presetElem(self, idx);
    auto* obj =
        reinterpret_cast<agl::utl::IParameterObj*>(presetElem(self, idx) + kPresetObjOffset);
    initListNode(elem + offset, name_addr, label_addr, meta_addr, obj);
    writeRawU32(elem + offset + 0x0cu, raw_bits);
}

void initPresetF32(u8* param, u32 raw_bits, u32 name_addr, u32 label_addr, u32 meta_addr, u8* obj) {
    botw::GuestLocal<be<u32>> val;
    *val = raw_bits;
    botw::GuestLocal<sead::SafeString> name;
    botw::GuestLocal<sead::SafeString> label;
    botw::GuestLocal<sead::SafeString> meta;
    initSafeString(*name, name_addr);
    initSafeString(*label, label_addr);
    initSafeString(*meta, meta_addr);
    botw::abi::call<void>(kParamInitF32, param, val.ptr(), name.ptr(), label.ptr(), meta.ptr(),
                          obj);
}

void initPresetS32(u8* param, s32 value, u32 name_addr, u32 label_addr, u32 meta_addr, u8* obj) {
    botw::GuestLocal<be<s32>> val;
    *val = value;
    botw::GuestLocal<sead::SafeString> name;
    botw::GuestLocal<sead::SafeString> label;
    botw::GuestLocal<sead::SafeString> meta;
    initSafeString(*name, name_addr);
    initSafeString(*label, label_addr);
    initSafeString(*meta, meta_addr);
    botw::abi::call<void>(kParamInitS32, param, val.ptr(), name.ptr(), label.ptr(), meta.ptr(),
                          obj);
}

void initPresetBool(u8* param, u8 value, u32 name_addr, u32 label_addr, u32 meta_addr, u8* obj) {
    botw::GuestLocal<u8> val;
    *val = value;
    botw::GuestLocal<sead::SafeString> name;
    botw::GuestLocal<sead::SafeString> label;
    botw::GuestLocal<sead::SafeString> meta;
    initSafeString(*name, name_addr);
    initSafeString(*label, label_addr);
    initSafeString(*meta, meta_addr);
    botw::abi::call<void>(kParamInitBool, param, val.ptr(), name.ptr(), label.ptr(), meta.ptr(),
                          obj);
}

void addFmtObjIdx(agl::utl::IParameterList& list, u32 obj_guest_addr, u32 fmt_addr, s32 idx) {
    botw::GuestLocal<sead::FixedSafeString<128>> fmt_buf;
    auto* name = botw::abi::call<sead::SafeString*>(kFormatFixedSafeString128, fmt_buf.ptr(),
                                                    botw::guest_to_host<const char>(fmt_addr), idx);
    list.addObj(botw::guest_to_host<agl::utl::IParameterObj>(obj_guest_addr), *name);
}

void addFmtObj(agl::utl::IParameterList& list, u32 obj_guest_addr, u32 fmt_addr) {
    botw::GuestLocal<sead::FixedSafeString<128>> fmt_buf;
    auto* name = botw::abi::call<sead::SafeString*>(kFormatFixedSafeString128, fmt_buf.ptr(),
                                                    botw::guest_to_host<const char>(fmt_addr));
    list.addObj(botw::guest_to_host<agl::utl::IParameterObj>(obj_guest_addr), *name);
}

void applyResArchive(agl::utl::IParameterIO& param_io, u8* res_obj) {
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    u8* data_ptr = *reinterpret_cast<gptr<u8>*>(res_obj + 0x04u);
    auto* res = botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor,
                                                                archive.ptr(), data_ptr);
    botw::GuestLocal<agl::utl::ResParameterArchive> archive_copy;
    archive_copy->mData = gptr<void>::from_raw(res->mData.raw());
    botw::abi::call<void>(kApplyResParamArchive, &param_io, archive_copy.ptr());
}

void initDungeonEnvStrParam(agl::utl::Parameter<sead::FixedSafeString<32>>& param) {
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &param);
    param.mVtable = gptr<const void>::from_raw(0x103030d0u);
    auto& s = param.mValue;
    s.mStringTop = s.mBuffer;
    s.mVtable = gptr<const void>::from_raw(0x10263950u);
    s.mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, &s);
    s.mVtable = gptr<const void>::from_raw(0x10302b50u);
    *botw::guest_to_host<u8>(s.mStringTop.raw()) = *botw::guest_to_host<const u8>(0x10263a00u);
    s.mVtable = gptr<const void>::from_raw(0x10302b80u);
}
#endif
} // namespace

WorldInfo* WorldInfo::construct(WorldInfo* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WorldInfo*>(kOperatorNew, static_cast<u32>(sizeof(WorldInfo)));
        if (!self)
            return nullptr;
    }
    {
        botw::GuestLocal<sead::SafeString> ext;
        ext->mStringTop = gptr<const char>::from_raw(0x10303370u);
        ext->mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(kParamIOCtor, self, &*ext, 0u);
    }
    self->mParamIOVtable = gptr<const void>::from_raw(0x103031a8u);
    self->mResourceVtable = gptr<const void>::from_raw(0x10302ca8u);
    botw::abi::call<void>(kResHandleCtor, self->mHandle);
    self->mBufferSize = 0;
    self->mBufferData = nullptr;
    return self;
#else
    return self;
#endif
}

DungeonEnv* DungeonEnv::construct(DungeonEnv* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DungeonEnv*>(kOperatorNew, static_cast<u32>(sizeof(DungeonEnv)));
        if (!self)
            return nullptr;
    }
    {
        botw::GuestLocal<sead::SafeString> ext(botw::guest_rodata_cstr("dgnenv"));
        botw::abi::call<void>(kParamIOCtor, &self->mParamIO, ext.ptr(), 0u);
    }
    self->mParamIO.mVtable = gptr<const void>::from_raw(0x10303210u);
    self->mResourceVtable = gptr<const void>::from_raw(0x10302cb8u);
    botw::abi::call<void>(kResHandleCtor, self->mHandle);

    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &self->mParam1d0);
    self->mParam1d0.mVtable = gptr<const void>::from_raw(0x10302fb0u);

    initDungeonEnvStrParam(self->mParam1e0);
    initDungeonEnvStrParam(self->mParam218);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mParamObj);
    self->mParamObj.mVtable = gptr<const void>::from_raw(0x10303160u);
    return self;
#else
    return self;
#endif
}

void Manager::onStageInit(s32 stage_type, u8 flag_a, u8 flag_b) {
#if BOTW_GUEST_LAYOUT
    mFlag651 = flag_b;
    mField652 = 0u;
    mStageType = stage_type;
    mField538 = 0u;
    mField53c = 30;
    mField653 = 0u;
    mCurStageType = stage_type;
    mField540 = 0u;
    mFlag650 = flag_a;
    mField544 = 1u;

    void* focus_mgr = botw::global_at<gptr<void>, kGlobalFocusMgr>().get();
    auto* focus_node = botw::abi::call<u8*>(kGetFocusNode, focus_mgr);
    const u32 raw_3390 = readRawU32(0x10303390u);

    if (focus_node != nullptr) {
        const u32 x_bits = *reinterpret_cast<const be<u32>*>(focus_node + 0x34u);
        const u32 y_bits = *reinterpret_cast<const be<u32>*>(focus_node + 0x38u);
        const u32 z_bits = *reinterpret_cast<const be<u32>*>(focus_node + 0x3cu);
        const u32 add_bits = readRawU32(0x10303428u);
        const f32 y_sum = std::bit_cast<f32>(y_bits) + std::bit_cast<f32>(add_bits);

        mPos500.x = x_bits;
        mPos500.y = y_bits;
        mPos500.z = z_bits;
        mPos50c.x = x_bits;
        mPos50c.y = std::bit_cast<u32>(y_sum);
        mPos50c.z = z_bits;

        mField5f8 = botw::abi::call<u32>(kCalcZoneIdx, this, &mPos500);

        botw::GuestLocal<ActorLinkBuf> actor_link;
        actor_link->flag0 = 0u;
        actor_link->flag8 = 0u;
        actor_link->handle = 0u;
        void* player_mgr = botw::global_at<gptr<void>, kGlobalPlayerMgr>().get();
        botw::abi::call<void>(kGetPlayerActorLink, player_mgr, actor_link.ptr());
        if (static_cast<u32>(actor_link->handle) != 0u) {
            const auto* pos = botw::abi::call<const u8*>(kGetActorPos, actor_link.ptr());
            const u32 px = *reinterpret_cast<const be<u32>*>(pos + 0x00u);
            const u32 py = *reinterpret_cast<const be<u32>*>(pos + 0x04u);
            const u32 pz = *reinterpret_cast<const be<u32>*>(pos + 0x08u);
            mPos518.x = px;
            mPos518.y = py;
            mPos518.z = pz;
            mPos524.x = px;
            mPos524.y = py;
            mPos524.z = pz;
        }
        mField5cc = raw_3390;
        mField5fc = static_cast<u32>(mField5f8);
        botw::abi::call<void>(kActorLinkDtor, actor_link.ptr(), 2);
    }

    botw::GuestLocal<StageLoadRequestBuf> load_req;
    botw::abi::call<void>(kLoadRequestCtorArgs, load_req.ptr(), 0x2000u, 1u, false);
    {
        botw::GuestLocal<sead::SafeString> requester;
        initSafeString(*requester, 0x10303644u);
        botw::abi::call<void>(kSafeStringCopy, load_req->data + 0x08u, requester.ptr());
    }

    const u32 raw_3380 = readRawU32(0x10303380u);
    u8* info_res = static_cast<u8*>(mInfoRes.get());
    if (info_res != nullptr) {
        ensureParamIORtti();
        u8* world_info = nullptr;
        const u32 info_vtbl = *reinterpret_cast<const be<u32>*>(info_res);
        const u32 rtti_fn = *botw::guest_to_host<const be<u32>>(info_vtbl + 0x0cu);
        if (botw::abi::call<u32>(rtti_fn, info_res, botw::guest_to_host<void>(kRttiType)) != 0u)
            world_info = info_res;

        if (mParamsInitialized == 0u) {
            const u32 raw_3384 = readRawU32(0x10303384u);
            const u32 raw_33c0 = readRawU32(0x103033c0u);
            const u32 raw_342c = readRawU32(0x1030342cu);
            const u32 raw_3430 = readRawU32(0x10303430u);
            const u32 raw_3434 = readRawU32(0x10303434u);
            const u32 raw_3438 = readRawU32(0x10303438u);
            const u32 raw_343c = readRawU32(0x1030343cu);
            const u32 raw_3440 = readRawU32(0x10303440u);
            const u32 raw_3444 = readRawU32(0x10303444u);
            const u32 raw_3448 = readRawU32(0x10303448u);
            const u32 raw_344c = readRawU32(0x1030344cu);
            const u32 raw_3450 = readRawU32(0x10303450u);
            const u32 raw_3454 = readRawU32(0x10303454u);
            const u32 raw_3458 = readRawU32(0x10303458u);
            const u32 raw_345c = readRawU32(0x1030345cu);
            const u32 raw_3460 = readRawU32(0x10303460u);

            for (s32 i = 0; i < static_cast<s32>(mPresetCount); ++i) {
                const u32 idx = static_cast<u32>(i);
                initPresetS32Inline(this, idx, 0x000u, 0, 0x1030352cu, 0x10303650u, 0x103035b0u);
                initPresetS32Inline(this, idx, 0x010u, 60, 0x10303678u, 0x1030368cu, 0x103035c0u);
                initPresetS32Inline(this, idx, 0x020u, 20, 0x103035d0u, 0x1030369cu, kIntMeta);
                initPresetS32Inline(this, idx, 0x030u, 15, 0x1030348cu, 0x103036acu, kIntMeta);
                initPresetS32Inline(this, idx, 0x040u, 5, 0x103036bcu, 0x103036d4u, kIntMeta);
                initPresetS32Inline(this, idx, 0x050u, 0, 0x103036e4u, 0x103036f8u, kIntMeta);
                initPresetBoolInline(this, idx, 0x060u, 0u, 0x10303708u, 0x10303718u, kBoolMeta);
                initPresetBoolInline(this, idx, 0x070u, 0u, 0x1030373cu, 0x10303750u, kBoolMeta);
                initPresetF32Inline(this, idx, 0x080u, raw_3430, 0x10303764u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x090u, raw_3430, 0x10303780u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x0a0u, raw_3430, 0x1030379cu, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x0b0u, raw_345c, 0x103037b8u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x0c0u, raw_3460, 0x103037d4u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x0d0u, raw_3458, 0x103037f0u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x0e0u, raw_3380, 0x1030380cu, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x0f0u, raw_3454, 0x10303828u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x100u, raw_3434, 0x10303844u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x110u, raw_33c0, 0x10303860u, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x120u, raw_3450, 0x1030387cu, kEmptyStr,
                                    kFloatMeta);
                initPresetF32Inline(this, idx, 0x130u, raw_342c, 0x10303898u, kEmptyStr,
                                    kFloatMeta);

                struct IndexedFloatParam {
                    u32 name_addr;
                    u32 raw_bits;
                };
                const std::array<IndexedFloatParam, 10> indexed_params = {{
                    {0x103038b8u, raw_342c},
                    {0x103038d8u, raw_342c},
                    {0x103038f8u, raw_344c},
                    {0x10303918u, raw_3448},
                    {0x10303938u, raw_3444},
                    {0x10303958u, raw_3440},
                    {0x10303978u, raw_343c},
                    {0x10303998u, raw_3438},
                    {0x103039b8u, raw_3434},
                    {0x103039d8u, raw_33c0},
                }};
                for (u32 k = 0; k < indexed_params.size(); ++k) {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* param = botw::abi::call<u8*>(kSafeArrayAt11x16,
                                                     presetElem(this, idx) + 0x130u, k + 1u);
                    initPresetF32(param, indexed_params[k].raw_bits, indexed_params[k].name_addr,
                                  kEmptyStr, kFloatMeta, obj);
                }

                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x1e0u, raw_3380, 0x10303538u, 0x103039f8u, 0x10303a08u,
                                  obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x1f0u, raw_3380, 0x10303544u, 0x10303a20u, 0x10303a08u,
                                  obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x200u, raw_3384, 0x103035f4u, 0x10303484u, 0x10303a08u,
                                  obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetS32(elem + 0x234u, 0, 0x10303a30u, 0x103034b4u, 0x10303a40u, obj);
                }
                {
                    botw::GuestLocal<std::array<u8, 0x10>> color_buf;
                    const f64 c = botw::f32_bits_to_f64(raw_3390);
                    void* color_ptr =
                        botw::abi::call<void*>(kColor4fCtor, color_buf.ptr(), c, c, c, c);
                    botw::GuestLocal<sead::SafeString> name;
                    botw::GuestLocal<sead::SafeString> label;
                    initSafeString(*name, 0x10303a50u);
                    initSafeString(*label, kEmptyStr);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    botw::abi::call<void>(kParamInitColor, elem + 0x244u, color_ptr, name.ptr(),
                                          label.ptr(), obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x260u, raw_3390, 0x10303a60u, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x270u, raw_3390, 0x10303a70u, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x280u, raw_3390, 0x10303468u, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x290u, raw_3380, 0x103034c4u, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    u8* elem = presetElem(this, idx);
                    initPresetF32(elem + 0x2a0u, raw_3380, 0x10303a84u, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* elem = presetElem(this, idx);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    initPresetF32(elem + 0x2b0u, raw_3390, 0x10303a9cu, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* elem = presetElem(this, idx);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    initPresetF32(elem + 0x2c0u, raw_3390, 0x103034d4u, kEmptyStr, kFloatMeta, obj);
                }
                {
                    u8* elem = presetElem(this, idx);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    initPresetS32(elem + 0x2d0u, 0, 0x10303ab4u, kEmptyStr, 0x10303600u, obj);
                }
                {
                    u8* elem = presetElem(this, idx);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    initPresetS32(elem + 0x2e0u, 0, 0x10303470u, kEmptyStr, kBoolMeta, obj);
                }
                {
                    u8* elem = presetElem(this, idx);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    initPresetBool(elem + 0x2f0u, 0u, 0x10303ac8u, kEmptyStr, kBoolMeta, obj);
                }
                {
                    u8* elem = presetElem(this, idx);
                    u8* obj = presetElem(this, idx) + kPresetObjOffset;
                    initPresetS32(elem + 0x300u, 0, 0x10303ad8u, kEmptyStr, 0x10303a40u, obj);
                }

                addFmtObjIdx(mWorldInfoParamIO, presetObjGuestAddr(this, idx), 0x10303610u, i);
            }

            const u32 env_pal_obj_base = mgrAddrAt(this, 6u) + 0x5e8u;

            for (s32 i = 0; i < EnvMgr::NumEnvAttributes; ++i) {
                const u32 env_addr = mgrAddrAt(this, 6u);
                const u32 off = (static_cast<u32>(i) < static_cast<u32>(EnvMgr::NumEnvAttributes))
                                    ? (static_cast<u32>(i) * 0xccu)
                                    : 0u;
                addFmtObjIdx(mWorldInfoParamIO, env_addr + 0x394bcu + off, 0x103034ecu, i);
            }
            for (s32 i = 0; i < EnvMgr::NumWeatherInfluences; ++i) {
                const u32 env_addr = mgrAddrAt(this, 6u);
                const u32 off =
                    (static_cast<u32>(i) < static_cast<u32>(EnvMgr::NumWeatherInfluences))
                        ? (static_cast<u32>(i) * 0xc4u)
                        : 0u;
                addFmtObjIdx(mWorldInfoParamIO, env_addr + 0x3c3b8u + off, 0x10303550u, i);
            }
            for (s32 i = 0; i < EnvMgr::NumRemains; ++i) {
                const u32 env_addr = mgrAddrAt(this, 6u);
                const u32 off = (static_cast<u32>(i) < static_cast<u32>(EnvMgr::NumRemains))
                                    ? (static_cast<u32>(i) * 0x104u)
                                    : 0u;
                addFmtObjIdx(mWorldInfoParamIO, env_addr + 0x3c708u + off, 0x10303ae8u, i);
            }
            for (s32 i = 0; i < EnvMgr::NumEnvPalettes; ++i) {
                addFmtObjIdx(mWorldInfoParamIO, env_pal_obj_base + static_cast<u32>(i) * 0x468u,
                             0x10303624u, i);
            }
            addFmtObj(mWorldInfoParamIO, mgrAddrAt(this, 6u) + 0x15cu, 0x10303af4u);
            for (s32 i = 0; i < EnvMgr::NumCdanAddFog; ++i) {
                const u32 env_addr = mgrAddrAt(this, 6u);
                const u32 off = (static_cast<u32>(i) < static_cast<u32>(EnvMgr::NumCdanAddFog))
                                    ? (static_cast<u32>(i) * 0x3cu)
                                    : 0u;
                addFmtObjIdx(mWorldInfoParamIO, env_addr + 0x391d4u + off, 0x103034fcu, i);
            }
            addFmtObj(mWorldInfoParamIO, mgrAddrAt(this, 6u) + 0x3cdd8u, 0x10303634u);
            addFmtObj(mWorldInfoParamIO, mgrAddrAt(this, 7u) + 0xa4u, 0x10303564u);

            const u32 base_pr_cloud = mgrAddrAt(this, 1u) + 0x5cu;
            const u32 base_pr_cloud_v = mgrAddrAt(this, 1u) + 0x3a4u;
            const u32 base_sky_pal0 = mgrAddrAt(this, 1u) + 0x12ecu;
            const u32 base_sky_pal2 = mgrAddrAt(this, 1u) + 0x17ccu;
            const u32 base_cloud_pat0 = mgrAddrAt(this, 1u) + 0x1cacu;
            const u32 base_cloud_pat2 = mgrAddrAt(this, 1u) + 0x1e20u;
            const u32 base_cloud_spd = mgrAddrAt(this, 1u) + 0x1f94u;

            for (s32 i = 0; i < 3; ++i) {
                const u32 idx = static_cast<u32>(i);
                addFmtObjIdx(mWorldInfoParamIO, base_pr_cloud + idx * 0x118u + 0xfcu, 0x10303b08u,
                             i);
                addFmtObjIdx(mWorldInfoParamIO, base_pr_cloud_v + idx * 0x518u + 0x270u,
                             0x10303b14u, i);
                addFmtObjIdx(mWorldInfoParamIO, base_pr_cloud_v + idx * 0x518u + 0x4fcu,
                             0x10303b24u, i);
            }
            const auto* global_mgr = botw::global_at<gptr<Manager>, kGlobalWorldMgr>().get();
            addFmtObj(mWorldInfoParamIO, mgrAddrAt(global_mgr, 1u) + 0x20a0u, 0x10303b34u);
            for (s32 i = 0; i < SkyMgr::NumSkyPalettes; ++i) {
                const u32 idx = static_cast<u32>(i);
                addFmtObjIdx(mWorldInfoParamIO, base_sky_pal0 + idx * 0x9cu + 0x80u, 0x10303b40u,
                             i);
                addFmtObjIdx(mWorldInfoParamIO, base_sky_pal2 + idx * 0x9cu + 0x80u, 0x10303b50u,
                             i);
            }
            for (s32 i = 0; i < SkyMgr::NumCloudPats; ++i) {
                const u32 idx = static_cast<u32>(i);
                addFmtObjIdx(mWorldInfoParamIO, base_cloud_pat0 + idx * 0x7cu + 0x60u, 0x10303b60u,
                             i);
                addFmtObjIdx(mWorldInfoParamIO, base_cloud_pat2 + idx * 0x7cu + 0x60u, 0x10303b70u,
                             i);
                addFmtObjIdx(mWorldInfoParamIO, base_cloud_spd + idx * 0x3cu + 0x20u, 0x10303570u,
                             i);
            }

            initListNode(reinterpret_cast<u8*>(&mDgnParam3bc), 0x10303b80u, kEmptyStr, 0x10303514u,
                         &mDgnParamObj);
            writeRawU32(reinterpret_cast<u8*>(&mDgnParam3bc) + 0x0cu, readRawU32(0x10303464u));

            botw::GuestLocal<sead::FixedSafeString<128>> fmt_buf_a;
            botw::GuestLocal<sead::FixedSafeString<128>> fmt_buf_b;
            botw::GuestLocal<std::array<u8, 0x2c>> holder_buf;
            botw::GuestLocal<sead::SafeString> dgn_label;
            botw::GuestLocal<sead::SafeString> dgn_meta;
            initSafeString(*dgn_label, kEmptyStr);
            initSafeString(*dgn_meta, 0x10302aa5u);

            {
                auto* str_tmp = botw::abi::call<sead::SafeString*>(
                    kFormatFixedSafeString128, fmt_buf_a.ptr(),
                    botw::guest_to_host<const char>(0x10303480u));
                auto* holder = botw::abi::call<sead::SafeString*>(kConstructShortNameHolder,
                                                                  holder_buf.ptr(), str_tmp);
                auto* name_str = botw::abi::call<sead::SafeString*>(
                    kFormatFixedSafeString128, fmt_buf_b.ptr(),
                    botw::guest_to_host<const char>(0x1030357cu));
                mDgnParam3cc.initializeListNodeImpl(name_str, dgn_label.ptr(), dgn_meta.ptr(),
                                                    &mDgnParamObj);

                const u32 dst_raw = mDgnParam3cc.mValue.mStringTop.raw();
                assureTermination(holder);
                u32 src_raw = holder->mStringTop.raw();
                if (dst_raw != src_raw) {
                    assureTermination(holder);
                    src_raw = holder->mStringTop.raw();
                    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
                    const auto* src = botw::guest_to_host<const u8>(src_raw);
                    auto* dst = botw::guest_to_host<u8>(dst_raw);
                    s32 len = 0;
                    if (*src != nul) {
                        while (true) {
                            ++len;
                            if (len > 0x80000) {
                                len = 0;
                                break;
                            }
                            if (src[len] == nul)
                                break;
                        }
                    }
                    const s32 buf_size = static_cast<s32>(mDgnParam3cc.mValue.mBufferSize);
                    if (len >= buf_size)
                        len = buf_size - 1;
                    botw::abi::call<void>(kMemMove, dst, src, static_cast<u32>(len), 0u);
                    dst[len] = nul;
                }
                botw::abi::call<void>(kDestroyShortNameHolder, holder, 0u);
            }

            {
                auto* str_tmp = botw::abi::call<sead::SafeString*>(
                    kFormatFixedSafeString128, fmt_buf_b.ptr(),
                    botw::guest_to_host<const char>(0x10303478u));
                auto* holder = botw::abi::call<sead::SafeString*>(kConstructShortNameHolder,
                                                                  holder_buf.ptr(), str_tmp);
                auto* name_str = botw::abi::call<sead::SafeString*>(
                    kFormatFixedSafeString128, fmt_buf_a.ptr(),
                    botw::guest_to_host<const char>(0x10303588u));
                botw::abi::call<void>(kParamInitFixedStr, &mDgnParam404, holder, name_str,
                                      dgn_label.ptr(), &mDgnParamObj);
            }

            {
                auto* obj_name = botw::abi::call<sead::SafeString*>(
                    kFormatFixedSafeString128, fmt_buf_b.ptr(),
                    botw::guest_to_host<const char>(0x10303b90u));
                mDungeonEnvParamIO.addObj(&mDgnParamObj, *obj_name);
            }
        }

        if (world_info != nullptr)
            applyResArchive(mWorldInfoParamIO, world_info);
    }

    if (static_cast<s32>(mCurStageType) == 2) {
        botw::GuestLocal<std::array<u8, 0x4c>> dgn_name_buf;
        botw::abi::call<void>(kConstructEmptyFixedSafeString64, dgn_name_buf.ptr());
        auto* stage_name = botw::abi::call<sead::SafeString*>(kGetStageName);
        assureTermination(stage_name);
        botw::abi::call<void>(kBufferedSafeStringFormat, dgn_name_buf.ptr(),
                              botw::guest_to_host<const char>(0x10303594u),
                              stage_name->mStringTop.get());
        botw::abi::call<void>(kBufferedSafeStringAppend, dgn_name_buf.ptr(),
                              botw::guest_to_host<const char>(0x10303b9cu));
        auto* dgn_name = reinterpret_cast<sead::SafeString*>(dgn_name_buf.ptr());
        assureTermination(dgn_name);

        botw::GuestLocal<sead::SafeString> dgn_path;
        dgn_path->mStringTop = dgn_name->mStringTop;
        dgn_path->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        u8* dgn_res = botw::abi::call<u8*>(kLoadDungeonEnv, mDungeonEnvResHandle, dgn_path.ptr(),
                                           load_req.ptr(), 0u);
        ensureParamIORtti();
        if (dgn_res != nullptr) {
            const u32 dgn_vtbl = *reinterpret_cast<const be<u32>*>(dgn_res);
            const u32 rtti_fn = *botw::guest_to_host<const be<u32>>(dgn_vtbl + 0x0cu);
            if (botw::abi::call<u32>(rtti_fn, dgn_res, botw::guest_to_host<void>(kRttiType)) != 0u)
                applyResArchive(mDungeonEnvParamIO, dgn_res);
        }
    }

    for (s32 i = 0; i < static_cast<s32>(mPresetCount); ++i) {
        const u32 idx = static_cast<u32>(i);
        writeRawU32(presetElem(this, idx) + 0x22cu, 0u);
        writeRawU32(presetElem(this, idx) + 0x230u, raw_3390);
        if (idx < 20u)
            mPresetWeights[idx] = raw_3380;
        else
            mPresetWeights[0] = raw_3380;
    }

    const u32 raw_3388 = readRawU32(0x10303388u);
    const u32 raw_3394 = readRawU32(0x10303394u);
    const u32 raw_3384 = readRawU32(0x10303384u);

    mField5a8 = raw_3380;
    mField600 = 0u;
    mParamsInitialized = 1u;
    mField5dc = raw_3388;
    mField620 = 0u;
    mField5a4 = raw_3394;
    mField64a = 0u;
    mField5b0 = raw_3380;
    mField5e0 = raw_3388;
    mField618 = 0u;
    mField64d = 0u;
    mField61c = 0u;
    mField60c = 0u;
    mField5b8 = raw_3390;
    mField59c = raw_3380;
    mField5e4 = raw_3388;
    mField5bc = raw_3380;
    mField64b = 1u;
    mField614 = 0u;
    mField5d4 = raw_3384;
    mField5ac = raw_3390;
    mField64e = 0u;
    mField604 = 0u;
    mField640 = 0u;
    mField649 = 0xffu;
    mField5d8 = raw_3388;
    mField5b4 = raw_3380;
    mField5a0 = raw_3380;
    mField610 = 0xffffffffu;

    botw::abi::call<void>(kTimeMgrInit, botw::guest_to_host<void>(mgrAddrAt(this, 0u)));
    if (auto* sky = botw::guest_to_host<SkyMgr>(mgrAddrAt(this, 1u)); sky != nullptr)
        sky->reset();
    else
        botw::abi::call<void>(kSkyMgrReset, static_cast<void*>(nullptr));
    botw::abi::call<void>(kMgr4Init, botw::guest_to_host<void>(mgrAddrAt(this, 4u)));
    botw::abi::call<void>(kMgr3Init, botw::guest_to_host<void>(mgrAddrAt(this, 3u)));
    botw::abi::call<void>(kEnvMgrInit, botw::guest_to_host<void>(mgrAddrAt(this, 6u)));
    {
        auto* mgr2 = botw::guest_to_host<u8>(mgrAddrAt(this, 2u));
        const u32 mgr2_vtbl = *reinterpret_cast<const be<u32>*>(mgr2 + 0x08u);
        const u32 mgr2_fn = *botw::guest_to_host<const be<u32>>(mgr2_vtbl + 0x6cu);
        botw::abi::call<void>(mgr2_fn, mgr2);
    }
    botw::abi::call<void>(kMgr7Init, botw::guest_to_host<void>(mgrAddrAt(this, 7u)));

    mField5e8 = raw_3380;
    mField5c0 = raw_3380;
    mField62c = 0u;
    mField5f0 = raw_3394;
    mField624 = 0u;
    mField5c4 = raw_3380;
    mField628 = 0u;
    mField5c8 = raw_3380;

    botw::abi::call<void>(kStageInitHelper1, this);
    botw::abi::call<void>(kStageInitHelper2, this, static_cast<s32>(mStageType));

    mField630 = 0u;
    mField598 = 0u;
    mField5ec = readRawU32(0x10303398u);

    botw::abi::call<void>(kStageInitHelper3, this);

    mField5d0 = raw_3390;
    mField64c = 0u;
    mField608 = 0u;
    botw::abi::call<void>(kLoadRequestDtor, load_req.ptr(), 0);
#else
    (void)stage_type;
    (void)flag_a;
    (void)flag_b;
#endif
}

void Manager::loadWorldInfoRes() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ResLoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtorArgs, &*req, 0x2000u, 1u, false);
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("wiWorldMgr"));
        botw::abi::call<void>(kSafeStringCopy, req->data + 0x08, &*requester);
    }
    {
        botw::GuestLocal<sead::SafeString> path(botw::guest_rodata_cstr("WorldMgr/normal.bwinfo"));
        mInfoRes = botw::abi::call<void*>(kResHandleLoad, mWorldInfoResHandle, &*path, &*req);
    }
    botw::abi::call<void>(kLoadRequestDtor, &*req, 0);
#endif
}

void Manager::calcManagers(sead::WorkerMgr* worker_mgr) {
#if BOTW_GUEST_LAYOUT
    if ((static_cast<u32>(mFlags) & 1u) == 0u)
        worker_mgr = nullptr;

    botw::abi::call<void>(kJobQueueClear, mJobQueue);

    const u32 count = static_cast<u32>(static_cast<s32>(mMgrs.mPtrNum));
    const u32 begin_addr = mMgrs.mPtrs.raw();
    const u32 end_addr = begin_addr + (count << 2);

    if (worker_mgr) {
        for (u32 cur = begin_addr; cur != end_addr; cur += 4u) {
            auto job = *botw::guest_to_host<gptr<JobView>>(cur);
            botw::abi::call<void>(kJobQueueEnque, mJobQueue, static_cast<JobView*>(job));
        }
        botw::GuestLocal<be<u32>> cores(7u);
        botw::GuestLocal<be<u32>> sync_type(0u);
        botw::GuestLocal<be<u32>> push_type(0u);
        botw::abi::call<void>(kWorkerMgrPushJobQueue, worker_mgr, botw::guest_rodata_cstr("calc"),
                              mJobQueue, &*cores, &*sync_type, &*push_type);
    } else {
        for (u32 cur = begin_addr; cur != end_addr; cur += 4u) {
            auto job = *botw::guest_to_host<gptr<JobView>>(cur);
            u32 invoke_fn = *botw::guest_to_host<be<u32>>(job->mVtable.raw() + 0x14u);
            botw::abi::call<void>(invoke_fn, static_cast<JobView*>(job));
        }
    }
#else
    (void)worker_mgr;
#endif
}

BOTW_EXPORT(0x03671b7c, &WorldInfo::construct);
BOTW_EXPORT(0x03671c28, &DungeonEnv::construct);
BOTW_EXPORT(0x03673f6c, &Manager::onStageInit);
BOTW_EXPORT(0x03677574, &Manager::loadWorldInfoRes);
BOTW_EXPORT(0x03677d58, &Manager::calcManagers);

} // namespace ksys::world
