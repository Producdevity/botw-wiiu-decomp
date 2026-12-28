#include "KingSystem/ActorSystem/actActorParamMgr.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"

#include <array>
#include <bit>

namespace ksys {

namespace {

[[maybe_unused]] constexpr u32 kUnit03776e24OperatorNew = 0x0308e578u;
[[maybe_unused]] constexpr u32 kUnit03776e24IDisposerCtor = 0x030a594cu;
[[maybe_unused]] constexpr u32 kUnit03776e24BufferedAssureTerm = 0x030b0fbcu;
[[maybe_unused]] constexpr u32 kUnit03776e24BufferedFormat = 0x030b0e10u;
[[maybe_unused]] constexpr u32 kUnit03776e24SafeStringAssign = 0x030b0cb8u;
[[maybe_unused]] constexpr u32 kUnit03776e24ResourceBaseCtor = 0x037e591cu;
[[maybe_unused]] constexpr u32 kUnit03776e24ParameterInitVec3 = 0x03771bacu;
[[maybe_unused]] constexpr u32 kUnit03776e24ParameterInitString = 0x0377190cu;
[[maybe_unused]] constexpr u32 kUnit03776e24LocalVec3Ctor = 0x03771c20u;
[[maybe_unused]] constexpr u32 kUnit03776e24LocalSafeStringCtor = 0x03771974u;
[[maybe_unused]] constexpr u32 kUnit03776e24LocalSafeStringDtor = 0x037719c4u;
[[maybe_unused]] constexpr u32 kUnit03776e24GetActorResHandle = 0x03743b58u;
[[maybe_unused]] constexpr u32 kUnit03776e24OnActorParamLoadFailed = 0x03743b94u;
[[maybe_unused]] constexpr u32 kUnit03776e24RegisterActorParamRes = 0x03743a18u;
[[maybe_unused]] constexpr u32 kUnit03776e24PrepareActorParamLoad = 0x0371eb40u;
[[maybe_unused]] constexpr u32 kUnit03776e24SimpleReqCtor = 0x037e5dd4u;
[[maybe_unused]] constexpr u32 kUnit03776e24LoadReqCtor = 0x037e5bfcu;
[[maybe_unused]] constexpr u32 kUnit03776e24LoadReqDtor = 0x037e5be8u;
[[maybe_unused]] constexpr u32 kUnit03776e24HandleIsLoaded = 0x037e6128u;
[[maybe_unused]] constexpr u32 kUnit03776e24HandleGetRes = 0x037e61a8u;
[[maybe_unused]] constexpr u32 kUnit03776e24HandleLoad = 0x037e6210u;
[[maybe_unused]] constexpr u32 kUnit03776e24HandleRelease = 0x037e6fbcu;
[[maybe_unused]] constexpr u32 kUnit03776e24BlockMove = 0x04004fd0u;

[[maybe_unused]] constexpr u32 kUnit03776e24SafeStringVtbl = 0x10263910u;
[[maybe_unused]] constexpr u32 kUnit03776e24BufferedSafeStringVtbl = 0x10263950u;
[[maybe_unused]] constexpr u32 kUnit03776e24NullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamObjBaseVtbl = 0x1030e3ccu;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamObjVtbl = 0x1030f0b8u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamVec3Vtbl = 0x1030ef98u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamF32Vtbl = 0x1030ef08u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamS32Vtbl = 0x1030ee78u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamStrRefVtbl = 0x1030f028u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamMetaStrAddr = 0x1030e2e4u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamMetaF32Addr = 0x1030e2e6u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamMetaS32Addr = 0x1030e2e7u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamMetaVec3Addr = 0x1030e2e8u;
[[maybe_unused]] constexpr u32 kUnit03776e24ZeroFloatAddr = 0x1030f1c0u;
[[maybe_unused]] constexpr u32 kUnit03776e24DefaultF32Addr = 0x1030f128u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamResTypeGuardAddr = 0x10495e28u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamResTypeInfoAddr = 0x10495e2cu;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamResTypeDescAddr = 0x1030bf18u;

[[maybe_unused]] constexpr u32 kUnit03776e24ParamObjSize = 0x228u;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamObjCompactSize = 0x1b4u;
[[maybe_unused]] constexpr u32 kUnit03776e24DummyHandleCount = 28u;
[[maybe_unused]] constexpr u32 kUnit03776e24DummyHandleStride = 0x30u;
[[maybe_unused]] constexpr s32 kUnit03776e24RegisteredSlotLimit = 25;
[[maybe_unused]] constexpr u32 kUnit03776e24ParamResBaseOffset = 0x220u;

struct Unit03776e24FactoryParamDesc {
    u16 offset;
    u32 vtbl_addr;
    bool has_str32;
};

struct Unit03776e24Vec3DefaultAddrs {
    u32 x_addr;
    u32 y_addr;
    u32 z_addr;
};

struct Unit03776e24ParamObjConfig {
    u32 vtbl_addr;
    u32 label_addr;
    u32 first_str_name;
    u32 first_vec_name;
    Unit03776e24Vec3DefaultAddrs first_vec_default;
    u32 second_vec_name;
    Unit03776e24Vec3DefaultAddrs second_vec_default;
    std::array<u32, 15> zero_vec_names;
    std::array<u32, 3> init_vec_names;
    u32 last_str_name;
};

struct Unit03776e24SimpleReq {
    u8 enabled;
    BOTW_PAD(0x01, 0x03);
    be<u32> lane_id;
    sead::SafeString requester;
    BOTW_PAD(0x10, 0x04);
    sead::SafeString path;
    BOTW_PAD(0x1c, 0x04);
};
BOTW_CHECK_SIZE(Unit03776e24SimpleReq, 0x20);

[[maybe_unused]] constexpr std::array<Unit03776e24FactoryParamDesc, 50> kUnit03776e24FactoryParams =
    {{
        {0x2ccu, 0x1030c238u, false}, {0x2dcu, 0x1030c3e8u, true},  {0x314u, 0x1030c1a8u, false},
        {0x324u, 0x1030c1a8u, false}, {0x334u, 0x1030c358u, false}, {0x34cu, 0x1030c238u, false},
        {0x35cu, 0x1030c238u, false}, {0x36cu, 0x1030c3e8u, true},  {0x3a4u, 0x1030c2c8u, false},
        {0x3b4u, 0x1030c2c8u, false}, {0x3c4u, 0x1030c1a8u, false}, {0x3d4u, 0x1030c238u, false},
        {0x3e4u, 0x1030c2c8u, false}, {0x3f4u, 0x1030c2c8u, false}, {0x404u, 0x1030c2c8u, false},
        {0x414u, 0x1030c2c8u, false}, {0x424u, 0x1030c2c8u, false}, {0x434u, 0x1030c2c8u, false},
        {0x444u, 0x1030c2c8u, false}, {0x454u, 0x1030c2c8u, false}, {0x464u, 0x1030c2c8u, false},
        {0x474u, 0x1030c2c8u, false}, {0x484u, 0x1030c2c8u, false}, {0x494u, 0x1030c2c8u, false},
        {0x4a4u, 0x1030c2c8u, false}, {0x4b4u, 0x1030c238u, false}, {0x4c4u, 0x1030c2c8u, false},
        {0x4d4u, 0x1030c3e8u, true},  {0x50cu, 0x1030c1a8u, false}, {0x51cu, 0x1030c2c8u, false},
        {0x52cu, 0x1030c2c8u, false}, {0x53cu, 0x1030c238u, false}, {0x54cu, 0x1030c2c8u, false},
        {0x55cu, 0x1030c2c8u, false}, {0x56cu, 0x1030c2c8u, false}, {0x57cu, 0x1030c2c8u, false},
        {0x58cu, 0x1030c2c8u, false}, {0x59cu, 0x1030c2c8u, false}, {0x5acu, 0x1030c238u, false},
        {0x5bcu, 0x1030c3e8u, true},  {0x5f4u, 0x1030c238u, false}, {0x604u, 0x1030c3e8u, true},
        {0x63cu, 0x1030c2c8u, false}, {0x64cu, 0x1030c2c8u, false}, {0x65cu, 0x1030c238u, false},
        {0x66cu, 0x1030c3e8u, true},  {0x6a4u, 0x1030c238u, false}, {0x6b4u, 0x1030c2c8u, false},
        {0x6c4u, 0x1030c238u, false}, {0x6d4u, 0x1030c3e8u, true},
    }};

#if BOTW_GUEST_LAYOUT
inline u32 readUnit03776e24U32(u8* base, u32 offset) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(base + offset));
}

inline void writeUnit03776e24U32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<be<u32>*>(base + offset) = value;
}

inline u32 readUnit03776e24GuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const be<u32>>(addr));
}

inline u8 readUnit03776e24GuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

template <s32 N> void initUnit03776e24FixedString(u8* dst, u32 intermediate_vtbl, u32 final_vtbl) {
    auto* str = reinterpret_cast<sead::FixedSafeString<N>*>(dst);
    str->mStringTop = str->mBuffer;
    str->mVtable = gptr<const void>::from_raw(kUnit03776e24SafeStringVtbl);
    str->mVtable = gptr<const void>::from_raw(kUnit03776e24BufferedSafeStringVtbl);
    str->mBufferSize = N;
    botw::abi::call<void>(kUnit03776e24BufferedAssureTerm, str);
    if (intermediate_vtbl != 0u)
        str->mVtable = gptr<const void>::from_raw(intermediate_vtbl);
    const u8 nul = readUnit03776e24GuestU8(kUnit03776e24NullCharAddr);
    *botw::guest_to_host<u8>(str->mStringTop.raw()) = nul;
    str->mVtable = gptr<const void>::from_raw(final_vtbl);
}

void initUnit03776e24ParamBase(u8* dst, u32 vtbl_addr) {
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, dst);
    writeUnit03776e24U32(dst, 0x08u, vtbl_addr);
}

void initUnit03776e24StringParamBase(u8* dst) {
    initUnit03776e24ParamBase(dst, kUnit03776e24ParamStrRefVtbl);
    writeUnit03776e24U32(dst, 0x0cu, kUnit03776e24NullCharAddr);
    writeUnit03776e24U32(dst, 0x10u, kUnit03776e24SafeStringVtbl);
}

void initUnit03776e24Vec3ParamValues(u8* field_ptr, u32 name_addr, u32 label_addr, u8* obj_ptr,
                                     u32 x_addr, u32 y_addr, u32 z_addr) {
    const u32 x_bits = readUnit03776e24GuestU32(x_addr);
    const u32 y_bits = readUnit03776e24GuestU32(y_addr);
    const u32 z_bits = readUnit03776e24GuestU32(z_addr);
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(name_addr));
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(label_addr));
    botw::GuestLocal<sead::SafeString> ss_meta(
        sead::SafeString::fromGuestAddr(kUnit03776e24ParamMetaVec3Addr));
    botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, field_ptr, ss_name.ptr(),
                          ss_label.ptr(), ss_meta.ptr(), obj_ptr);
    writeUnit03776e24U32(field_ptr, 0x0cu, x_bits);
    writeUnit03776e24U32(field_ptr, 0x10u, y_bits);
    writeUnit03776e24U32(field_ptr, 0x14u, z_bits);
}

void initUnit03776e24LocalVec3Param(u8* field_ptr, u32 name_addr, u32 label_addr, u8* obj_ptr,
                                    u32 zero_addr, bool use_ctors) {
    botw::GuestLocal<sead::Vector3f> vec;
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    if (use_ctors) {
        const f32 zero_val = std::bit_cast<f32>(readUnit03776e24GuestU32(zero_addr));
        auto* vec_ptr = botw::abi::call<sead::Vector3f*>(kUnit03776e24LocalVec3Ctor, vec.ptr(),
                                                         zero_val, zero_val, zero_val);
        auto* name_ptr =
            botw::abi::call<sead::SafeString*>(kUnit03776e24LocalSafeStringCtor, ss_name.ptr(),
                                               botw::guest_to_host<const char>(name_addr), 0u);
        auto* label_ptr =
            botw::abi::call<sead::SafeString*>(kUnit03776e24LocalSafeStringCtor, ss_label.ptr(),
                                               botw::guest_to_host<const char>(label_addr), 0u);
        botw::abi::call<void>(kUnit03776e24ParameterInitVec3, field_ptr, vec_ptr, name_ptr,
                              label_ptr, obj_ptr);
    } else {
        const u32 zero_bits = readUnit03776e24GuestU32(zero_addr);
        auto* raw_vec = reinterpret_cast<u8*>(vec.ptr());
        writeUnit03776e24U32(raw_vec, 0x00u, zero_bits);
        writeUnit03776e24U32(raw_vec, 0x04u, zero_bits);
        writeUnit03776e24U32(raw_vec, 0x08u, zero_bits);
        *ss_name = sead::SafeString::fromGuestAddr(name_addr);
        *ss_label = sead::SafeString::fromGuestAddr(label_addr);
        botw::abi::call<void>(kUnit03776e24ParameterInitVec3, field_ptr, vec.ptr(), ss_name.ptr(),
                              ss_label.ptr(), obj_ptr);
    }
    botw::abi::call<void>(kUnit03776e24LocalSafeStringDtor, ss_label.ptr(), 2u);
    botw::abi::call<void>(kUnit03776e24LocalSafeStringDtor, ss_name.ptr(), 2u);
}

u8* constructUnit03776e24ParamObj(u8* self, const Unit03776e24ParamObjConfig& cfg) {
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kUnit03776e24OperatorNew, kUnit03776e24ParamObjSize);
        if (self == nullptr)
            return nullptr;
    }

    writeUnit03776e24U32(self, 0x00u, kUnit03776e24ParamObjBaseVtbl);
    u8* const obj_ptr = self + 0x04u;
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj_ptr);
    writeUnit03776e24U32(self, 0x1cu, kUnit03776e24ParamObjVtbl);
    writeUnit03776e24U32(self, 0x00u, cfg.vtbl_addr);

    initUnit03776e24StringParamBase(self + 0x20u);
    for (u32 idx = 0u; idx < 20u; ++idx) {
        initUnit03776e24ParamBase(self + 0x34u + idx * 0x18u, kUnit03776e24ParamVec3Vtbl);
    }
    initUnit03776e24StringParamBase(self + 0x214u);

    {
        botw::GuestLocal<sead::SafeString> ss_name(
            sead::SafeString::fromGuestAddr(cfg.first_str_name));
        botw::GuestLocal<sead::SafeString> ss_label(
            sead::SafeString::fromGuestAddr(cfg.label_addr));
        botw::GuestLocal<sead::SafeString> ss_meta(
            sead::SafeString::fromGuestAddr(kUnit03776e24ParamMetaStrAddr));
        botw::GuestLocal<sead::SafeString> ss_val(sead::SafeString::fromGuestAddr(cfg.label_addr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, self + 0x20u, ss_name.ptr(),
                              ss_label.ptr(), ss_meta.ptr(), obj_ptr);
        botw::abi::call<void>(kUnit03776e24SafeStringAssign, self + 0x2cu, ss_val.ptr());
    }

    initUnit03776e24Vec3ParamValues(self + 0x34u, cfg.first_vec_name, cfg.label_addr, obj_ptr,
                                    cfg.first_vec_default.x_addr, cfg.first_vec_default.y_addr,
                                    cfg.first_vec_default.z_addr);
    initUnit03776e24Vec3ParamValues(self + 0x4cu, cfg.second_vec_name, cfg.label_addr, obj_ptr,
                                    cfg.second_vec_default.x_addr, cfg.second_vec_default.y_addr,
                                    cfg.second_vec_default.z_addr);

    for (u32 idx = 0u; idx < cfg.zero_vec_names.size(); ++idx) {
        initUnit03776e24Vec3ParamValues(self + 0x64u + idx * 0x18u, cfg.zero_vec_names[idx],
                                        cfg.label_addr, obj_ptr, kUnit03776e24ZeroFloatAddr,
                                        kUnit03776e24ZeroFloatAddr, kUnit03776e24ZeroFloatAddr);
    }

    for (u32 idx = 0u; idx < cfg.init_vec_names.size(); ++idx) {
        initUnit03776e24LocalVec3Param(self + 0x1ccu + idx * 0x18u, cfg.init_vec_names[idx],
                                       cfg.label_addr, obj_ptr, kUnit03776e24ZeroFloatAddr,
                                       idx != 0u);
    }

    {
        botw::GuestLocal<sead::SafeString> ss_val(sead::SafeString::NoInitTag{});
        botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
        auto* val_ptr =
            botw::abi::call<sead::SafeString*>(kUnit03776e24LocalSafeStringCtor, ss_val.ptr(),
                                               botw::guest_to_host<const char>(cfg.label_addr), 0u);
        auto* name_ptr = botw::abi::call<sead::SafeString*>(
            kUnit03776e24LocalSafeStringCtor, ss_name.ptr(),
            botw::guest_to_host<const char>(cfg.last_str_name), 0u);
        auto* label_ptr =
            botw::abi::call<sead::SafeString*>(kUnit03776e24LocalSafeStringCtor, ss_label.ptr(),
                                               botw::guest_to_host<const char>(cfg.label_addr), 0u);
        botw::abi::call<void>(kUnit03776e24ParameterInitString, self + 0x214u, val_ptr, name_ptr,
                              label_ptr, obj_ptr);
        botw::abi::call<void>(kUnit03776e24LocalSafeStringDtor, ss_label.ptr(), 2u);
        botw::abi::call<void>(kUnit03776e24LocalSafeStringDtor, ss_name.ptr(), 2u);
        botw::abi::call<void>(kUnit03776e24LocalSafeStringDtor, ss_val.ptr(), 2u);
    }

    return self;
}

bool isUnit03776e24SafeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs,
                                   u8 nul) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_addr = lhs.mStringTop.raw();
    rhs.callAssureTermination();
    const u32 rhs_addr = rhs.mStringTop.raw();
    if (lhs_addr == rhs_addr)
        return true;

    const auto* lhs_bytes = botw::guest_to_host<const u8>(lhs_addr);
    const auto* rhs_bytes = botw::guest_to_host<const u8>(rhs_addr);
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        if (lhs_bytes[i] != rhs_bytes[i])
            return false;
        if (lhs_bytes[i] == nul)
            return true;
    }
    return false;
}

u8* castUnit03776e24ParamRes(u8* raw_res) {
    auto& type_guard = botw::global_at<be<u32>, kUnit03776e24ParamResTypeGuardAddr>();
    auto& type_info = botw::global_at<be<u32>, kUnit03776e24ParamResTypeInfoAddr>();
    if (static_cast<u32>(type_guard) == 0u) {
        type_info = kUnit03776e24ParamResTypeDescAddr;
        type_guard = 1u;
    }
    if (raw_res == nullptr)
        return nullptr;

    const u32 res_addr = botw::host_to_guest(raw_res);
    const u32 vtbl_addr = readUnit03776e24GuestU32(res_addr);
    const u32 check_fn = readUnit03776e24GuestU32(vtbl_addr + 0x0cu);
    if (botw::abi::call<s32>(check_fn, raw_res,
                             botw::global_ptr_at<u8, kUnit03776e24ParamResTypeInfoAddr>()) == 0) {
        return nullptr;
    }

    const u32 base_addr = res_addr - kUnit03776e24ParamResBaseOffset;
    return base_addr != 0u ? botw::guest_to_host<u8>(base_addr) : nullptr;
}

void copyUnit03776e24ToBuffered(u8* dst_buf_str, const sead::SafeString& src_str, u8 nul) {
    const u32 dst_addr = readUnit03776e24U32(dst_buf_str, 0x00u);
    src_str.callAssureTermination();
    const u32 src_addr = src_str.mStringTop.raw();
    if (dst_addr == src_addr)
        return;

    src_str.callAssureTermination();
    const u32 scan_addr = src_str.mStringTop.raw();
    const auto* scan_bytes = botw::guest_to_host<const u8>(scan_addr);
    s32 len = 0;
    if (scan_bytes[0] != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                len = 0;
                break;
            }
            if (scan_bytes[len] == nul)
                break;
        }
    }

    const s32 buf_size = static_cast<s32>(readUnit03776e24U32(dst_buf_str, 0x08u));
    if (len >= buf_size)
        len = buf_size - 1;

    botw::abi::call<void>(kUnit03776e24BlockMove, dst_addr, src_addr, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(len)) = nul;
}

u8* lookupUnit03776e24DummyRes(act::ActorParamMgr* mgr, u32 res_type) {
    u8* handle = reinterpret_cast<u8*>(mgr->mDummyHandles);
    if (res_type < kUnit03776e24DummyHandleCount)
        handle += res_type * kUnit03776e24DummyHandleStride;
    return castUnit03776e24ParamRes(botw::abi::call<u8*>(kUnit03776e24HandleGetRes, handle));
}
#endif

[[maybe_unused]] u8* constructParamFactory_03728638(u8* self, u32 work_add, f32 work_scale) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kUnit03776e24OperatorNew, 0x764u);
        if (self == nullptr)
            return nullptr;
    }

    const u32 self_addr = botw::host_to_guest(self);
    writeUnit03776e24U32(self, 0x00u, 0u);
    writeUnit03776e24U32(self, 0x04u, 0u);
    writeUnit03776e24U32(self, 0x08u, self_addr);
    writeUnit03776e24U32(self, 0x0cu, 0u);
    botw::abi::call<void>(kUnit03776e24IDisposerCtor, self + 0x10u);
    writeUnit03776e24U32(self, 0x4cu, 0x1027a5dcu);
    writeUnit03776e24U32(self, 0x1cu, 0x1027a614u);
    initUnit03776e24FixedString<32>(self + 0x20u, 0x1030bde8u, 0x1030be18u);
    writeUnit03776e24U32(self, 0x4cu, 0x1027a624u);
    writeUnit03776e24U32(self, 0x1cu, 0x1027a664u);
    writeUnit03776e24U32(self, 0x50u, std::bit_cast<u32>(work_scale));
    writeUnit03776e24U32(self, 0x54u, work_add);
    writeUnit03776e24U32(self, 0x1cu, 0x1030bee8u);
    writeUnit03776e24U32(self, 0x4cu, 0x1030c608u);
    writeUnit03776e24U32(self, 0x4cu, 0x1030cb08u);
    writeUnit03776e24U32(self, 0x1cu, 0x1030c038u);

    u8* const res = self + 0x58u;
    {
        botw::GuestLocal<sead::SafeString> ext(sead::SafeString::fromGuestAddr(0x1030c158u));
        botw::abi::call<void>(agl::utl::kIParameterIOCtor, res, ext.ptr(), 0u);
    }
    writeUnit03776e24U32(res, 0x190u, 0x1cu);
    writeUnit03776e24U32(res, 0x20u, 0x1030c550u);
    writeUnit03776e24U32(res, 0x18cu, 0x1030beb8u);
    initUnit03776e24FixedString<128>(res + 0x194u, 0x1030bd08u, 0x1030bd38u);
    botw::abi::call<void>(kUnit03776e24ResourceBaseCtor, res + 0x220u);
    writeUnit03776e24U32(res, 0x20u, 0x1033c340u);
    writeUnit03776e24U32(res, 0x238u, 0x1033c3e8u);
    writeUnit03776e24U32(res, 0x18cu, 0x1033c3d8u);
    writeUnit03776e24U32(res, 0x220u, 0x1033c3f8u);

    for (u32 idx = 0u; idx < 5u; ++idx) {
        u8* const obj_ptr = res + 0x240u + idx * 0x1cu;
        botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj_ptr);
        writeUnit03776e24U32(obj_ptr, 0x18u, 0x1030c5c0u);
    }

    for (const auto& desc : kUnit03776e24FactoryParams) {
        u8* const field_ptr = res + desc.offset;
        initUnit03776e24ParamBase(field_ptr, desc.vtbl_addr);
        if (desc.has_str32) {
            initUnit03776e24FixedString<32>(field_ptr + 0x0cu, 0x1030bde8u, 0x1030be18u);
        }
    }
    return self;
#else
    (void)work_add;
    (void)work_scale;
    return self;
#endif
}

[[maybe_unused]] u8* constructParamObj_0374b320(u8* self) {
#if BOTW_GUEST_LAYOUT
    static constexpr Unit03776e24ParamObjConfig kConfig = {
        0x1030e554u,
        0x103100f8u,
        0x103100f0u,
        0x10310180u,
        {0x103100e8u, 0x1030fde0u, 0x103100ecu},
        0x10310114u,
        {0x1030fde8u, 0x1030fdecu, 0x1030fdf0u},
        {
            0x10310224u,
            0x1031023cu,
            0x10310254u,
            0x10310274u,
            0x103100fcu,
            0x10310198u,
            0x10310294u,
            0x103102acu,
            0x103101b0u,
            0x10310128u,
            0x103102c0u,
            0x103102d4u,
            0x10310144u,
            0x103101d0u,
            0x103101e4u,
        },
        {0x10310158u, 0x103101fcu, 0x1031016cu},
        0x10310214u,
    };
    return constructUnit03776e24ParamObj(self, kConfig);
#else
    return self;
#endif
}

[[maybe_unused]] u8* constructParamObj_03749fe8(u8* self) {
#if BOTW_GUEST_LAYOUT
    static constexpr Unit03776e24ParamObjConfig kConfig = {
        0x1030e524u,
        0x1030fdfcu,
        0x1030fdf4u,
        0x1030fe84u,
        {0x1030fddcu, 0x1030fde0u, 0x1030fde4u},
        0x1030fe18u,
        {0x1030fde8u, 0x1030fdecu, 0x1030fdf0u},
        {
            0x1030ff28u,
            0x1030ff40u,
            0x1030ff58u,
            0x1030ff78u,
            0x1030fe00u,
            0x1030fe9cu,
            0x1030ff98u,
            0x1030ffb0u,
            0x1030feb4u,
            0x1030fe2cu,
            0x1030ffc4u,
            0x1030ffd8u,
            0x1030fe48u,
            0x1030fed4u,
            0x1030fee8u,
        },
        {0x1030fe5cu, 0x1030ff00u, 0x1030fe70u},
        0x1030ff18u,
    };
    return constructUnit03776e24ParamObj(self, kConfig);
#else
    return self;
#endif
}

[[maybe_unused]] u8* constructParamObj_0374ce60(u8* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kUnit03776e24OperatorNew, kUnit03776e24ParamObjCompactSize);
        if (self == nullptr)
            return nullptr;
    }

    writeUnit03776e24U32(self, 0x00u, kUnit03776e24ParamObjBaseVtbl);
    u8* const obj_ptr = self + 0x04u;
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj_ptr);
    writeUnit03776e24U32(self, 0x1cu, kUnit03776e24ParamObjVtbl);
    writeUnit03776e24U32(self, 0x00u, 0x1030e584u);

    for (u32 idx = 0u; idx < 14u; ++idx) {
        initUnit03776e24ParamBase(self + 0x20u + idx * 0x18u, kUnit03776e24ParamVec3Vtbl);
    }
    initUnit03776e24ParamBase(self + 0x170u, kUnit03776e24ParamF32Vtbl);
    initUnit03776e24ParamBase(self + 0x180u, kUnit03776e24ParamS32Vtbl);
    initUnit03776e24StringParamBase(self + 0x190u);
    initUnit03776e24ParamBase(self + 0x1a4u, kUnit03776e24ParamF32Vtbl);

    constexpr u32 kLabelAddr = 0x1031058cu;
    initUnit03776e24Vec3ParamValues(self + 0x20u, 0x10310618u, kLabelAddr, obj_ptr, 0x103100ecu,
                                    0x1031057cu, 0x10310580u);
    initUnit03776e24Vec3ParamValues(self + 0x38u, 0x103105a0u, kLabelAddr, obj_ptr, 0x10310584u,
                                    0x10310588u, 0x1030fc40u);

    static constexpr std::array<u32, 12> kZeroVecNames = {
        0x103106a4u, 0x103106bcu, 0x10310630u, 0x103105b4u, 0x103106d4u, 0x103106e8u,
        0x103105d0u, 0x10310650u, 0x10310664u, 0x103105e4u, 0x1031067cu, 0x103105f8u,
    };
    for (u32 idx = 0u; idx < kZeroVecNames.size(); ++idx) {
        initUnit03776e24Vec3ParamValues(self + 0x50u + idx * 0x18u, kZeroVecNames[idx], kLabelAddr,
                                        obj_ptr, kUnit03776e24ZeroFloatAddr,
                                        kUnit03776e24ZeroFloatAddr, kUnit03776e24ZeroFloatAddr);
    }

    const u32 default_f32_bits = readUnit03776e24GuestU32(kUnit03776e24DefaultF32Addr);
    {
        botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(0x103106fcu));
        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(kLabelAddr));
        botw::GuestLocal<sead::SafeString> ss_meta(
            sead::SafeString::fromGuestAddr(kUnit03776e24ParamMetaF32Addr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, self + 0x170u, ss_name.ptr(),
                              ss_label.ptr(), ss_meta.ptr(), obj_ptr);
        writeUnit03776e24U32(self, 0x17cu, default_f32_bits);
    }
    {
        botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(0x1031060cu));
        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(kLabelAddr));
        botw::GuestLocal<sead::SafeString> ss_meta(
            sead::SafeString::fromGuestAddr(kUnit03776e24ParamMetaS32Addr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, self + 0x180u, ss_name.ptr(),
                              ss_label.ptr(), ss_meta.ptr(), obj_ptr);
        writeUnit03776e24U32(self, 0x18cu, 0u);
    }
    {
        botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(0x10310694u));
        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(kLabelAddr));
        botw::GuestLocal<sead::SafeString> ss_meta(
            sead::SafeString::fromGuestAddr(kUnit03776e24ParamMetaStrAddr));
        botw::GuestLocal<sead::SafeString> ss_val(sead::SafeString::fromGuestAddr(kLabelAddr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, self + 0x190u, ss_name.ptr(),
                              ss_label.ptr(), ss_meta.ptr(), obj_ptr);
        botw::abi::call<void>(kUnit03776e24SafeStringAssign, self + 0x19cu, ss_val.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(0x10310590u));
        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(kLabelAddr));
        botw::GuestLocal<sead::SafeString> ss_meta(
            sead::SafeString::fromGuestAddr(kUnit03776e24ParamMetaF32Addr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, self + 0x1a4u, ss_name.ptr(),
                              ss_label.ptr(), ss_meta.ptr(), obj_ptr);
        writeUnit03776e24U32(self, 0x1b0u, default_f32_bits);
    }
    return self;
#else
    return self;
#endif
}

[[maybe_unused]] u8* loadActorParamResource_03739fc0(act::ActorParamMgr* mgr, u8* actor_param,
                                                     u32 res_type, const char* actor_name,
                                                     const char* extension,
                                                     const char* resource_name,
                                                     res::Handle* pack_handle, void* res_arg,
                                                     u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> ss_resource_name(resource_name);
    botw::GuestLocal<sead::SafeString> ss_extension(extension);
    botw::GuestLocal<sead::FixedSafeString<128>> path_buf(sead::SafeString::NoInitTag{});
    initUnit03776e24FixedString<128>(reinterpret_cast<u8*>(path_buf.ptr()), 0u, 0x1030bd38u);
    const u8 nul = readUnit03776e24GuestU8(kUnit03776e24NullCharAddr);

    botw::GuestLocal<sead::SafeString> ss_default_name(
        sead::SafeString::fromGuestAddr(0x1030de50u));
    const bool use_dummy =
        isUnit03776e24SafeStringEqual(*ss_resource_name, *ss_default_name, nul) ||
        readUnit03776e24GuestU8(ss_resource_name->mStringTop.raw()) == nul;

    u8* result = nullptr;
    if (use_dummy) {
        botw::abi::call<void>(kUnit03776e24BufferedFormat, path_buf.ptr(),
                              botw::guest_to_host<const char>(0x1030de58u), actor_name,
                              resource_name, extension);
        result = lookupUnit03776e24DummyRes(mgr, res_type);
        if (result != nullptr) {
            if (res_type == 9u)
                return result;
            copyUnit03776e24ToBuffered(result + 0x194u, *path_buf, nul);
            if (static_cast<s32>(res_type) < kUnit03776e24RegisteredSlotLimit)
                botw::abi::call<void>(kUnit03776e24RegisterActorParamRes, actor_param, res_type,
                                      result);
            return result;
        }
    } else {
        u8* const res_handle = botw::abi::call<u8*>(kUnit03776e24GetActorResHandle, actor_param);
        botw::abi::call<void>(kUnit03776e24BufferedFormat, path_buf.ptr(),
                              botw::guest_to_host<const char>(0x1030de64u), actor_name,
                              resource_name, extension);

        botw::GuestLocal<Unit03776e24SimpleReq> simple_req;
        botw::abi::call<void>(kUnit03776e24SimpleReqCtor, simple_req.ptr());
        simple_req->enabled = 1u;
        botw::abi::call<void>(kUnit03776e24SafeStringAssign, &simple_req->requester,
                              actor_param + 0x08u);
        botw::abi::call<void>(kUnit03776e24SafeStringAssign, &simple_req->path, path_buf.ptr());
        simple_req->lane_id = 2u;

        result = castUnit03776e24ParamRes(botw::abi::call<u8*>(
            kUnit03776e24HandleLoad, res_handle, path_buf.ptr(), simple_req.ptr(), 0u));
        botw::abi::call<void>(kUnit03776e24LoadReqDtor, simple_req.ptr(), 0u);

        if (result == nullptr) {
            if (botw::abi::call<s32>(kUnit03776e24HandleIsLoaded, pack_handle) == 0) {
                mgr->loadActorPack(pack_handle,
                                   *reinterpret_cast<const sead::SafeString*>(actor_param + 0x08u),
                                   lane_id);
            }

            botw::GuestLocal<res::LoadRequest> load_req;
            botw::abi::call<void>(kUnit03776e24LoadReqCtor, load_req.ptr());
            botw::GuestLocal<sead::SafeString> ss_actor_arg(actor_name);
            botw::GuestLocal<sead::SafeString> ss_ext_arg(extension);
            botw::GuestLocal<sead::SafeString> ss_res_arg(resource_name);
            botw::abi::call<void>(kUnit03776e24PrepareActorParamLoad, mgr, path_buf.ptr(),
                                  load_req.ptr(), res_arg, ss_actor_arg.ptr(), ss_ext_arg.ptr(),
                                  ss_res_arg.ptr(), pack_handle, lane_id, actor_param + 0x08u);

            result = castUnit03776e24ParamRes(botw::abi::call<u8*>(
                kUnit03776e24HandleLoad, res_handle, path_buf.ptr(), load_req.ptr(), 0u));
            if (result == nullptr) {
                botw::abi::call<void>(kUnit03776e24HandleIsLoaded, res_handle);
                auto* const req_bytes = reinterpret_cast<u8*>(load_req.ptr());
                if (readUnit03776e24U32(req_bytes, 0x3cu) != 0u) {
                    writeUnit03776e24U32(req_bytes, 0x3cu, 0u);
                    req_bytes[0x18u] = 0u;
                    result = castUnit03776e24ParamRes(botw::abi::call<u8*>(
                        kUnit03776e24HandleLoad, res_handle, path_buf.ptr(), load_req.ptr(), 0u));
                    if (result == nullptr)
                        botw::abi::call<void>(kUnit03776e24HandleIsLoaded, res_handle);
                }
            }
            botw::abi::call<void>(kUnit03776e24LoadReqDtor, load_req.ptr(), 0u);
        }

        if (result != nullptr) {
            if (res_type == 9u) {
                botw::abi::call<void>(kUnit03776e24HandleRelease, res_handle);
                return result;
            }
            copyUnit03776e24ToBuffered(result + 0x194u, *path_buf, nul);
            if (static_cast<s32>(res_type) < kUnit03776e24RegisteredSlotLimit)
                botw::abi::call<void>(kUnit03776e24RegisterActorParamRes, actor_param, res_type,
                                      result);
            return result;
        }

        botw::abi::call<void>(kUnit03776e24OnActorParamLoadFailed, actor_param);
    }

    botw::GuestLocal<sead::SafeString> ss_dummy_ext(sead::SafeString::fromGuestAddr(0x1030de70u));
    if (!isUnit03776e24SafeStringEqual(*ss_extension, *ss_dummy_ext, nul))
        actor_param[0x06u] = 1u;

    result = lookupUnit03776e24DummyRes(mgr, res_type);
    botw::GuestLocal<sead::FixedSafeString<128>> dummy_path(sead::SafeString::NoInitTag{});
    initUnit03776e24FixedString<128>(reinterpret_cast<u8*>(dummy_path.ptr()), 0u, 0x1030bd38u);
    botw::abi::call<void>(kUnit03776e24BufferedFormat, dummy_path.ptr(),
                          botw::guest_to_host<const char>(0x1030de78u), actor_name, extension);
    if (result == nullptr)
        return nullptr;

    copyUnit03776e24ToBuffered(result + 0x194u, *dummy_path, nul);
    if (static_cast<s32>(res_type) < kUnit03776e24RegisteredSlotLimit)
        botw::abi::call<void>(kUnit03776e24RegisterActorParamRes, actor_param, res_type, result);
    return result;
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

} // namespace

BOTW_EXPORT(0x03728638, &constructParamFactory_03728638);
BOTW_EXPORT(0x0374b320, &constructParamObj_0374b320);
BOTW_EXPORT(0x03749fe8, &constructParamObj_03749fe8);
BOTW_EXPORT(0x0374ce60, &constructParamObj_0374ce60);
BOTW_EXPORT(0x03739fc0, &loadActorParamResource_03739fc0);

} // namespace ksys
