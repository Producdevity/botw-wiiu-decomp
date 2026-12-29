#include "KingSystem/ActorSystem/actActorParamMgr.h"
#include "botw/abi.h"
#include "botw/globals.h"

#if BOTW_GUEST_LAYOUT
namespace detail_03776e24p2 {

constexpr u32 kFnBufferedFormat = 0x030b0e10u;
constexpr u32 kFnSafeStringAssign = 0x030b0cb8u;
constexpr u32 kFnGetActorResHandle = 0x03743b58u;
constexpr u32 kFnOnActorParamLoadFailed = 0x03743b94u;
constexpr u32 kFnRegisterActorParamRes = 0x03743a18u;
constexpr u32 kFnPrepareActorParamLoad = 0x0371eb40u;
constexpr u32 kFnSimpleReqCtor = 0x037e5dd4u;
constexpr u32 kFnLoadReqCtor = 0x037e5bfcu;
constexpr u32 kFnLoadReqDtor = 0x037e5be8u;
constexpr u32 kFnHandleIsLoaded = 0x037e6128u;
constexpr u32 kFnHandleGetRes = 0x037e61a8u;
constexpr u32 kFnHandleLoad = 0x037e6210u;
constexpr u32 kFnHandleRelease = 0x037e6fbcu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

constexpr u32 kBufferedSafeStringVtbl = 0x10263950u;
constexpr u32 kFixedSafeString128Vtbl = 0x1030bd38u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kDummyHandleCount = 28u;
constexpr u32 kDummyHandleStride = 0x30u;
constexpr s32 kRegisteredSlotLimit = 25;
constexpr u32 kParamResBaseOffset = 0x220u;
constexpr u32 kDirectReturnResType = 9u;
constexpr u32 kActorParamFailedFlagOffset = 0x06u;
constexpr u32 kActorParamNameOffset = 0x08u;
constexpr u32 kParamResPathOffset = 0x194u;
constexpr u32 kLoadReqRetryFlagOffset = 0x18u;
constexpr u32 kLoadReqRetryCountOffset = 0x3cu;
constexpr u32 kDefaultLaneId = 2u;

struct ActorParamResConfig {
    u32 default_name_addr;
    u32 dummy_fmt_addr;
    u32 res_fmt_addr;
    u32 dummy_ext_addr;
    u32 fail_fmt_addr;
    u32 type_guard_addr;
    u32 type_info_addr;
    u32 type_desc_addr;
};

struct SimpleLoadReq {
    u8 enabled;
    BOTW_PAD(0x01, 0x03);
    botw::be<u32> lane_id;
    sead::SafeString requester;
    BOTW_PAD(0x10, 0x04);
    sead::SafeString path;
    BOTW_PAD(0x1c, 0x04);
};
BOTW_CHECK_SIZE(SimpleLoadReq, 0x20);
BOTW_CHECK_OFFSET(SimpleLoadReq, lane_id, 0x04);
BOTW_CHECK_OFFSET(SimpleLoadReq, requester, 0x08);
BOTW_CHECK_OFFSET(SimpleLoadReq, path, 0x14);

constexpr ActorParamResConfig kConfig037397b0 = {
    0x1030de18u, 0x1030de20u, 0x1030de2cu, 0x1030de38u,
    0x1030de40u, 0x1048ca24u, 0x10495b1cu, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03738fa0 = {
    0x1030dde0u, 0x1030dde8u, 0x1030ddf4u, 0x1030de00u,
    0x1030de08u, 0x10486850u, 0x10495e24u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03738790 = {
    0x1030dda8u, 0x1030ddb0u, 0x1030ddbcu, 0x1030ddc8u,
    0x1030ddd0u, 0x10492524u, 0x10495e20u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03737f80 = {
    0x1030dd70u, 0x1030dd78u, 0x1030dd84u, 0x1030dd90u,
    0x1030dd98u, 0x10495e18u, 0x10495e1cu, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03737770 = {
    0x1030dd38u, 0x1030dd40u, 0x1030dd4cu, 0x1030dd58u,
    0x1030dd60u, 0x10495e10u, 0x10495e14u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03736f60 = {
    0x1030dd00u, 0x1030dd08u, 0x1030dd14u, 0x1030dd20u,
    0x1030dd28u, 0x1048ce2cu, 0x10495b24u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03736750 = {
    0x1030dcc8u, 0x1030dcd0u, 0x1030dcdcu, 0x1030dce8u,
    0x1030dcf0u, 0x10488e34u, 0x10495b18u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03735f40 = {
    0x1030dc90u, 0x1030dc98u, 0x1030dca4u, 0x1030dcb0u,
    0x1030dcb8u, 0x1048cdf8u, 0x10495e0cu, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03735730 = {
    0x1030dc58u, 0x1030dc60u, 0x1030dc6cu, 0x1030dc78u,
    0x1030dc80u, 0x10493cecu, 0x10495b20u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03734f20 = {
    0x1030dc20u, 0x1030dc28u, 0x1030dc34u, 0x1030dc40u,
    0x1030dc48u, 0x104868acu, 0x10495b14u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03734710 = {
    0x1030dbe8u, 0x1030dbf0u, 0x1030dbfcu, 0x1030dc08u,
    0x1030dc10u, 0x10495e04u, 0x10495e08u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03733f00 = {
    0x1030dbb0u, 0x1030dbb8u, 0x1030dbc4u, 0x1030dbd0u,
    0x1030dbd8u, 0x10488600u, 0x10495e00u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig037336f0 = {
    0x1030db78u, 0x1030db80u, 0x1030db8cu, 0x1030db98u,
    0x1030dba0u, 0x10486434u, 0x10495dfcu, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig03732ee0 = {
    0x1030db40u, 0x1030db48u, 0x1030db54u, 0x1030db60u,
    0x1030db68u, 0x10490600u, 0x10495df8u, 0x1030bf18u,
};

constexpr ActorParamResConfig kConfig037326d0 = {
    0x1030db08u, 0x1030db10u, 0x1030db1cu, 0x1030db28u,
    0x1030db30u, 0x10493258u, 0x10495df4u, 0x1030bf18u,
};

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline u32 readU32(const u8* base, u32 offset) {
    return static_cast<u32>(
        *botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset));
}

inline void writeU32(u8* base, u32 offset, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + offset) = value;
}

void initFixedString128(sead::FixedSafeString<128>* str, u8 nul) {
    str->mStringTop = str->mBuffer;
    str->mVtable = botw::gptr<const void>::from_raw(kBufferedSafeStringVtbl);
    str->mBufferSize = 128;
    str->assureTerminationImpl_();
    *botw::guest_to_host<u8>(str->mStringTop.raw()) = nul;
    str->mVtable = botw::gptr<const void>::from_raw(kFixedSafeString128Vtbl);
}

bool isSafeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs, u8 nul) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_addr = lhs.mStringTop.raw();
    rhs.callAssureTermination();
    const u32 rhs_addr = rhs.mStringTop.raw();
    if (lhs_addr == rhs_addr)
        return true;

    for (u32 idx = 0u; idx <= static_cast<u32>(sead::SafeString::kMaxLength); ++idx) {
        const u8 lhs_ch = readGuestU8(lhs_addr + idx);
        const u8 rhs_ch = readGuestU8(rhs_addr + idx);
        if (lhs_ch != rhs_ch)
            return false;
        if (lhs_ch == nul)
            return true;
    }
    return false;
}

u8* castParamRes(u8* raw_res, const ActorParamResConfig& cfg) {
    auto& type_guard = *botw::guest_to_host<botw::be<u32>>(cfg.type_guard_addr);
    auto& type_info = *botw::guest_to_host<botw::be<u32>>(cfg.type_info_addr);
    if (static_cast<u32>(type_guard) == 0u) {
        type_info = cfg.type_desc_addr;
        type_guard = 1u;
    }
    if (raw_res == nullptr)
        return nullptr;

    const u32 res_addr = botw::host_to_guest(raw_res);
    const u32 vtbl_addr = readGuestU32(res_addr);
    const u32 check_fn = readGuestU32(vtbl_addr + 0x0cu);
    if (botw::abi::call<s32>(check_fn, raw_res, botw::guest_to_host<u8>(cfg.type_info_addr)) == 0) {
        return nullptr;
    }

    const u32 base_addr = res_addr - kParamResBaseOffset;
    return base_addr != 0u ? botw::guest_to_host<u8>(base_addr) : nullptr;
}

void copyToBuffered(u8* dst_buf_str, const sead::SafeString& src_str, u8 nul) {
    const u32 dst_addr = readU32(dst_buf_str, 0x00u);
    src_str.callAssureTermination();
    const u32 src_addr = src_str.mStringTop.raw();
    if (dst_addr == src_addr)
        return;

    src_str.callAssureTermination();
    const u32 scan_addr = src_str.mStringTop.raw();
    s32 len = 0;
    if (readGuestU8(scan_addr) != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                len = 0;
                break;
            }
            if (readGuestU8(scan_addr + static_cast<u32>(len)) == nul)
                break;
        }
    }

    const s32 buf_size = static_cast<s32>(readU32(dst_buf_str, 0x08u));
    if (len >= buf_size)
        len = buf_size - 1;

    botw::abi::call<void>(kFnOSBlockMove, dst_addr, src_addr, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(len)) = nul;
}

u8* lookupDummyRes(ksys::act::ActorParamMgr* mgr, u32 res_type, const ActorParamResConfig& cfg) {
    u8* handle = reinterpret_cast<u8*>(mgr->mDummyHandles);
    if (res_type < kDummyHandleCount)
        handle = addGuestOffset(handle, res_type * kDummyHandleStride);
    return castParamRes(botw::abi::call<u8*>(kFnHandleGetRes, handle), cfg);
}

u8* loadActorParamResourceImpl(ksys::act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                               const char* actor_name, const char* extension,
                               const char* resource_name, ksys::res::Handle* pack_handle,
                               void* res_arg, u32 lane_id, const ActorParamResConfig& cfg) {
    botw::GuestLocal<sead::SafeString> ss_resource_name(resource_name);
    botw::GuestLocal<sead::SafeString> ss_extension(extension);
    botw::GuestLocal<sead::FixedSafeString<128>> path_buf(sead::SafeString::NoInitTag{});
    const u8 nul = readGuestU8(kNullCharAddr);
    initFixedString128(path_buf.ptr(), nul);

    botw::GuestLocal<sead::SafeString> ss_default_name(
        sead::SafeString::fromGuestAddr(cfg.default_name_addr));
    const bool use_dummy = isSafeStringEqual(*ss_resource_name, *ss_default_name, nul) ||
                           readGuestU8(ss_resource_name->mStringTop.raw()) == nul;

    u8* result = nullptr;
    if (use_dummy) {
        botw::abi::call<void>(kFnBufferedFormat, path_buf.ptr(),
                              botw::guest_to_host<const char>(cfg.dummy_fmt_addr), actor_name,
                              resource_name, extension);
        result = lookupDummyRes(mgr, res_type, cfg);
        if (result != nullptr) {
            if (res_type == kDirectReturnResType)
                return result;
            copyToBuffered(addGuestOffset(result, kParamResPathOffset), *path_buf, nul);
            if (static_cast<s32>(res_type) < kRegisteredSlotLimit)
                botw::abi::call<void>(kFnRegisterActorParamRes, actor_param, res_type, result);
            return result;
        }
    } else {
        u8* const res_handle = botw::abi::call<u8*>(kFnGetActorResHandle, actor_param);
        botw::abi::call<void>(kFnBufferedFormat, path_buf.ptr(),
                              botw::guest_to_host<const char>(cfg.res_fmt_addr), actor_name,
                              resource_name, extension);

        botw::GuestLocal<SimpleLoadReq> simple_req;
        botw::abi::call<void>(kFnSimpleReqCtor, simple_req.ptr());
        simple_req->enabled = 1u;
        botw::abi::call<void>(kFnSafeStringAssign, &simple_req->requester,
                              addGuestOffset(actor_param, kActorParamNameOffset));
        botw::abi::call<void>(kFnSafeStringAssign, &simple_req->path, path_buf.ptr());
        simple_req->lane_id = kDefaultLaneId;

        result = castParamRes(
            botw::abi::call<u8*>(kFnHandleLoad, res_handle, path_buf.ptr(), simple_req.ptr(), 0u),
            cfg);
        botw::abi::call<void>(kFnLoadReqDtor, simple_req.ptr(), 0u);

        if (result == nullptr) {
            if (botw::abi::call<s32>(kFnHandleIsLoaded, pack_handle) == 0) {
                mgr->loadActorPack(pack_handle,
                                   *reinterpret_cast<const sead::SafeString*>(
                                       addGuestOffset(actor_param, kActorParamNameOffset)),
                                   lane_id);
            }

            botw::GuestLocal<ksys::res::LoadRequest> load_req;
            botw::abi::call<void>(kFnLoadReqCtor, load_req.ptr());
            botw::GuestLocal<sead::SafeString> ss_actor_arg(actor_name);
            botw::GuestLocal<sead::SafeString> ss_ext_arg(extension);
            botw::GuestLocal<sead::SafeString> ss_res_arg(resource_name);
            botw::abi::call<void>(kFnPrepareActorParamLoad, mgr, path_buf.ptr(), load_req.ptr(),
                                  res_arg, ss_actor_arg.ptr(), ss_ext_arg.ptr(), ss_res_arg.ptr(),
                                  pack_handle, lane_id,
                                  addGuestOffset(actor_param, kActorParamNameOffset));

            result = castParamRes(
                botw::abi::call<u8*>(kFnHandleLoad, res_handle, path_buf.ptr(), load_req.ptr(), 0u),
                cfg);
            if (result == nullptr) {
                botw::abi::call<void>(kFnHandleIsLoaded, res_handle);
                auto* const req_bytes = reinterpret_cast<u8*>(load_req.ptr());
                if (readU32(req_bytes, kLoadReqRetryCountOffset) != 0u) {
                    writeU32(req_bytes, kLoadReqRetryCountOffset, 0u);
                    *addGuestOffset(req_bytes, kLoadReqRetryFlagOffset) = 0u;
                    result = castParamRes(botw::abi::call<u8*>(kFnHandleLoad, res_handle,
                                                               path_buf.ptr(), load_req.ptr(), 0u),
                                          cfg);
                    if (result == nullptr)
                        botw::abi::call<void>(kFnHandleIsLoaded, res_handle);
                }
            }
            botw::abi::call<void>(kFnLoadReqDtor, load_req.ptr(), 0u);
        }

        if (result != nullptr) {
            if (res_type == kDirectReturnResType) {
                botw::abi::call<void>(kFnHandleRelease, res_handle);
                return result;
            }
            copyToBuffered(addGuestOffset(result, kParamResPathOffset), *path_buf, nul);
            if (static_cast<s32>(res_type) < kRegisteredSlotLimit)
                botw::abi::call<void>(kFnRegisterActorParamRes, actor_param, res_type, result);
            return result;
        }

        botw::abi::call<void>(kFnOnActorParamLoadFailed, actor_param);
    }

    botw::GuestLocal<sead::SafeString> ss_dummy_ext(
        sead::SafeString::fromGuestAddr(cfg.dummy_ext_addr));
    if (!isSafeStringEqual(*ss_extension, *ss_dummy_ext, nul))
        *addGuestOffset(actor_param, kActorParamFailedFlagOffset) = 1u;

    result = lookupDummyRes(mgr, res_type, cfg);
    botw::GuestLocal<sead::FixedSafeString<128>> dummy_path(sead::SafeString::NoInitTag{});
    initFixedString128(dummy_path.ptr(), nul);
    botw::abi::call<void>(kFnBufferedFormat, dummy_path.ptr(),
                          botw::guest_to_host<const char>(cfg.fail_fmt_addr), actor_name,
                          extension);
    if (result == nullptr)
        return nullptr;

    copyToBuffered(addGuestOffset(result, kParamResPathOffset), *dummy_path, nul);
    if (static_cast<s32>(res_type) < kRegisteredSlotLimit)
        botw::abi::call<void>(kFnRegisterActorParamRes, actor_param, res_type, result);
    return result;
}

} // namespace detail_03776e24p2
#endif

namespace ksys {

u8* loadActorParamResource_037397b0(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig037397b0);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03738fa0(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03738fa0);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03738790(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03738790);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03737f80(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03737f80);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03737770(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03737770);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03736f60(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03736f60);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03736750(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03736750);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03735f40(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03735f40);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03735730(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03735730);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03734f20(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03734f20);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03734710(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03734710);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03733f00(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03733f00);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_037336f0(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig037336f0);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_03732ee0(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig03732ee0);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

u8* loadActorParamResource_037326d0(act::ActorParamMgr* mgr, u8* actor_param, u32 res_type,
                                    const char* actor_name, const char* extension,
                                    const char* resource_name, res::Handle* pack_handle,
                                    void* res_arg, u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    return detail_03776e24p2::loadActorParamResourceImpl(
        mgr, actor_param, res_type, actor_name, extension, resource_name, pack_handle, res_arg,
        lane_id, detail_03776e24p2::kConfig037326d0);
#else
    (void)mgr;
    (void)actor_param;
    (void)res_type;
    (void)actor_name;
    (void)extension;
    (void)resource_name;
    (void)pack_handle;
    (void)res_arg;
    (void)lane_id;
    return nullptr;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x037397b0, &ksys::loadActorParamResource_037397b0);
BOTW_EXPORT(0x03738fa0, &ksys::loadActorParamResource_03738fa0);
BOTW_EXPORT(0x03738790, &ksys::loadActorParamResource_03738790);
BOTW_EXPORT(0x03737f80, &ksys::loadActorParamResource_03737f80);
BOTW_EXPORT(0x03737770, &ksys::loadActorParamResource_03737770);
BOTW_EXPORT(0x03736f60, &ksys::loadActorParamResource_03736f60);
BOTW_EXPORT(0x03736750, &ksys::loadActorParamResource_03736750);
BOTW_EXPORT(0x03735f40, &ksys::loadActorParamResource_03735f40);
BOTW_EXPORT(0x03735730, &ksys::loadActorParamResource_03735730);
BOTW_EXPORT(0x03734f20, &ksys::loadActorParamResource_03734f20);
BOTW_EXPORT(0x03734710, &ksys::loadActorParamResource_03734710);
BOTW_EXPORT(0x03733f00, &ksys::loadActorParamResource_03733f00);
BOTW_EXPORT(0x037336f0, &ksys::loadActorParamResource_037336f0);
BOTW_EXPORT(0x03732ee0, &ksys::loadActorParamResource_03732ee0);
BOTW_EXPORT(0x037326d0, &ksys::loadActorParamResource_037326d0);
