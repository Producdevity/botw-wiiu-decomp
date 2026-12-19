// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/RigidBody/Shape/physShapeParamObj.h"

#include <cstring>

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
static constexpr u32 kOSBlockMove = 0x04004fd0u;

static constexpr u32 kEmptyCharAddr = 0x10263a00u;
static constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
static constexpr u32 kZeroVec3Addr = 0x10549dd0u;
static constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
static constexpr u32 kParamObjVtable = 0x1032f484u;
static constexpr u32 kFixedStr32BaseVtable = 0x1032f014u;
static constexpr u32 kFixedStr32Vtable = 0x1032f044u;
static constexpr u32 kParamStr32Vtable = 0x1032f2f4u;
static constexpr u32 kParamF32Vtable = 0x1032f1d4u;
static constexpr u32 kParamS32Vtable = 0x1032f144u;
static constexpr u32 kParamBoolVtable = 0x1032f0b4u;
static constexpr u32 kMetaBoolAddr = 0x1032f00cu;
static constexpr u32 kMetaS32Addr = 0x1032f00du;
static constexpr u32 kMetaF32Addr = 0x1032f00eu;
static constexpr u32 kMetaVec3Addr = 0x1032f00fu;
static constexpr u32 kMetaStr32Addr = 0x1032f011u;
static constexpr u32 kDefaultCodeNameAddr = 0x1032f39cu;

inline void copySafeStringToFixed(sead::FixedSafeString<32>& dst, const sead::SafeString& src) {
    const u32 dst_raw = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_raw = src.mStringTop.raw();
    if (dst_raw == src_raw)
        return;

    src.callAssureTermination();
    const u32 scan_raw = src.mStringTop.raw();
    const u8 nul = *botw::guest_to_host<const u8>(kEmptyCharAddr);
    s32 len = 0;
    if (*botw::guest_to_host<const u8>(scan_raw) != nul) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (*botw::guest_to_host<const u8>(scan_raw + static_cast<u32>(len)) == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(kOSBlockMove, dst_raw, src_raw, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_raw + static_cast<u32>(len)) = nul;
}

inline void initFixedString32(sead::FixedSafeString<32>& str, u32 final_vtable) {
    str.mStringTop = str.mBuffer;
    str.mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    str.mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringInit, &str);
    str.mVtable = gptr<const void>::from_raw(final_vtable);
}

void initStrParam(ShapeParamObj* obj, agl::utl::Parameter<sead::FixedSafeString<32>>& param,
                  u32 name_addr, const sead::SafeString& default_src) {
    botw::GuestLocal<sead::FixedSafeString<32>> default_val(sead::SafeString::NoInitTag{});
    initFixedString32(*default_val, kFixedStr32BaseVtable);
    copySafeStringToFixed(*default_val, default_src);
    default_val->mVtable = gptr<const void>::from_raw(kFixedStr32Vtable);

    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &param);
    param.mVtable = gptr<const void>::from_raw(kParamStr32Vtable);
    initFixedString32(param.mValue, kFixedStr32BaseVtable);
    *botw::guest_to_host<u8>(param.mValue.mStringTop.raw()) =
        *botw::guest_to_host<const u8>(kEmptyCharAddr);
    param.mValue.mVtable = gptr<const void>::from_raw(kFixedStr32Vtable);

    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(kMetaStr32Addr));
    botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &param, name.ptr(), name.ptr(),
                          meta.ptr(), obj);
    copySafeStringToFixed(param.mValue, *default_val);
}

void initF32Param(ShapeParamObj* obj, agl::utl::Parameter<f32>& param, u32 name_addr,
                  u32 default_addr) {
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &param);
    param.mVtable = gptr<const void>::from_raw(kParamF32Vtable);
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(kMetaF32Addr));
    botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &param, name.ptr(), name.ptr(),
                          meta.ptr(), obj);
    std::memcpy(&param.mValue, botw::guest_to_host<const void>(default_addr), sizeof(be<f32>));
}

void initVec3Param(ShapeParamObj* obj, agl::utl::Parameter<sead::Vector3f>& param, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &param);
    param.mVtable = gptr<const void>::from_raw(ShapeParamObj::kParamVec3Vtable);
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(kMetaVec3Addr));
    botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &param, name.ptr(), name.ptr(),
                          meta.ptr(), obj);
    std::memcpy(&param.mValue, botw::guest_to_host<const void>(kZeroVec3Addr),
                sizeof(sead::Vector3f));
}
#endif

inline void copyRawF32(be<f32>& dst, const be<f32>& src) {
    dst = static_cast<f32>(static_cast<f64>(static_cast<f32>(src)));
}

inline void copyRawVec3(sead::Vector3f& dst, const sead::Vector3f& src) {
    copyRawF32(dst.x, src.x);
    copyRawF32(dst.y, src.y);
    copyRawF32(dst.z, src.z);
}

} // namespace

ShapeParamObj* ShapeParamObj::construct(ShapeParamObj* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<ShapeParamObj*>(agl::utl::kOperatorNew, 0x1c4u);
        if (!self)
            return nullptr;
    }

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, self);
    self->mVtable = gptr<const void>::from_raw(kParamObjVtable);

    const auto& empty_str = *botw::guest_to_host<const sead::SafeString>(kEmptySafeStringAddr);
    initStrParam(self, self->shape_type, 0x1032f3f0u, empty_str);
    initF32Param(self, self->radius, 0x1032f38cu, 0x1032f384u);
    initF32Param(self, self->convex_radius, 0x1032f3d4u, 0x1032f388u);
    initVec3Param(self, self->translate_0, 0x1032f3bcu);
    initVec3Param(self, self->translate_1, 0x1032f3c8u);
    initVec3Param(self, self->rotate, 0x1032f394u);

    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1032f3fcu));
        botw::abi::call<void>(agl::utl::kParameterBaseCtor, &self->vertex_num);
        self->vertex_num.mVtable = gptr<const void>::from_raw(kParamS32Vtable);
        botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(kMetaS32Addr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &self->vertex_num, name.ptr(),
                              name.ptr(), meta.ptr(), self);
        self->vertex_num.mValue = 0;
    }

    self->vertices.mSize = 0;
    self->vertices.mBuffer = nullptr;

    initStrParam(self, self->material, 0x1032f408u, empty_str);
    initStrParam(self, self->sub_material, 0x1032f414u, empty_str);
    {
        botw::GuestLocal<sead::SafeString> default_code(
            sead::SafeString::fromGuestAddr(kDefaultCodeNameAddr));
        initStrParam(self, self->wall_code, 0x1032f3e4u, *default_code);
    }
    {
        botw::GuestLocal<sead::SafeString> default_code(
            sead::SafeString::fromGuestAddr(kDefaultCodeNameAddr));
        initStrParam(self, self->floor_code, 0x1032f424u, *default_code);
    }

    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1032f3a4u));
        botw::abi::call<void>(agl::utl::kParameterBaseCtor, &self->item_code_disable_stick);
        self->item_code_disable_stick.mVtable = gptr<const void>::from_raw(kParamBoolVtable);
        botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(kMetaBoolAddr));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &self->item_code_disable_stick,
                              name.ptr(), name.ptr(), meta.ptr(), self);
        self->item_code_disable_stick.mValue = false;
    }

    return self;
#else
    return self;
#endif
}

bool ShapeParamObj::parse(const agl::utl::ResParameterObj& res_obj, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (vertices.mBuffer) {
        for (s32 i = 0; i < static_cast<s32>(vertices.mSize); ++i) {
            auto* elem = &vertices.mBuffer[i];
            const u32 dtor_fn = *botw::guest_to_host<be<u32>>(elem->mVtable.raw() + 0x0cu);
            botw::abi::call<void>(dtor_fn, elem, 2);
        }
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrPtr)->get();
        void* contain_heap =
            botw::abi::call<void*>(kFindContainHeapFn, heap_mgr, vertices.mBuffer.get());
        const u32 heap_vtbl =
            *botw::guest_to_host<be<u32>>(botw::host_to_guest(contain_heap) + 0x0cu);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x3cu);
        botw::abi::call<void>(free_fn, contain_heap, vertices.mBuffer.get());
        vertices.mSize = 0;
        vertices.mBuffer = nullptr;
    }

    struct ApplyArgs {
        agl::utl::ResParameterObj res;
        be<u32> zero;
    };
    const f32 blend_ratio = *botw::guest_to_host<be<f32>>(0x1032f430u);
    {
        botw::GuestLocal<ApplyArgs> args(ApplyArgs{res_obj, 0u});
        botw::abi::call<void>(kApplyResParamObjFn, this, 0u, &args->res, &args->zero, 0u,
                              blend_ratio);
    }

    const s32 num_vertices = static_cast<s32>(vertex_num.mValue);
    if (num_vertices > 0) {
        void* alloc_heap = heap;
        if (!alloc_heap) {
            void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrPtr)->get();
            alloc_heap = botw::abi::call<void*>(kGetCurrentHeapFn, heap_mgr);
        }
        const u32 heap_vtbl =
            *botw::guest_to_host<be<u32>>(botw::host_to_guest(alloc_heap) + 0x0cu);
        const u32 alloc_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x34u);
        auto* buf = botw::abi::call<agl::utl::Parameter<sead::Vector3f>*>(
            alloc_fn, alloc_heap, static_cast<u32>(num_vertices) * 24u, 4);
        if (buf) {
            for (s32 i = 0; i < num_vertices; ++i) {
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, &buf[i]);
                buf[i].mVtable = gptr<const void>::from_raw(kParamVec3Vtable);
            }
            vertices.mBuffer = buf;
            vertices.mSize = num_vertices;
        }

        const auto* zero_vec = botw::guest_to_host<sead::Vector3f>(0x10549dd0u);
        for (s32 i = 0; i < num_vertices; ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> name(sead::SafeString::NoInitTag{});
            botw::abi::call<void>(kFormatVertexNameFn, name.ptr(),
                                  botw::guest_rodata_cstr("vertex_%d"), i);
            auto* elem = (static_cast<u32>(i) < static_cast<u32>(static_cast<s32>(vertices.mSize)))
                             ? &vertices.mBuffer[i]
                             : vertices.mBuffer.get();
            botw::GuestLocal<sead::SafeString> label(sead::SafeString::fromGuestAddr(0x1032f434u));
            botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x1032f010u));
            elem->initializeListNode(*name, *label, *meta, this);
            elem->mValue = *zero_vec;
        }

        botw::GuestLocal<ApplyArgs> args(ApplyArgs{res_obj, 0u});
        botw::abi::call<void>(kApplyResParamObjFn, this, 0u, &args->res, &args->zero, 0u,
                              blend_ratio);
    }
    return true;
#else
    (void)res_obj;
    (void)heap;
    return true;
#endif
}

s32 ShapeParamObj::getShapeType() const {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    const auto call_assure = [](const void* s) {
        const u32 vtbl =
            static_cast<u32>(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(s) + 4));
        const u32 fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x1cu));
        botw::abi::call<void>(fn, s);
    };
    const auto matches = [&](u32 literal_addr) -> bool {
        botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(literal_addr));
        call_assure(&shape_type.mValue);
        call_assure(&shape_type.mValue);
        const u32 lhs_before = shape_type.mValue.mStringTop.raw();
        call_assure(rhs.ptr());
        const u32 rhs_after = rhs->mStringTop.raw();
        if (lhs_before == rhs_after)
            return true;
        const u32 lhs_addr = shape_type.mValue.mStringTop.raw();
        const u32 rhs_addr = rhs->mStringTop.raw();
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 a = *botw::guest_to_host<const u8>(lhs_addr + i);
            const u8 b = *botw::guest_to_host<const u8>(rhs_addr + i);
            if (a != b)
                return false;
            if (a == nul)
                return true;
        }
        return false;
    };

    if (matches(0x1032f454u))
        return 0;
    if (matches(0x1032f448u))
        return 1;
    if (matches(0x1032f46cu))
        return 3;
    if (matches(0x1032f450u))
        return 2;
    if (matches(0x1032f478u))
        return 4;
    if (matches(0x1032f45cu))
        return 6;
    return -1;
#else
    return -1;
#endif
}

void ShapeParamObj::getSphere(SphereShapeParam* param) const {
    copyRawF32(param->radius, radius.mValue);
    copyRawVec3(param->translate, translate_0.mValue);
    botw::abi::tail_call<void>(kGetCommonFn, this, &param->common);
}

void ShapeParamObj::getCapsule(CapsuleShapeParam* param) const {
    copyRawF32(param->radius, radius.mValue);
    copyRawVec3(param->vertex_a, translate_0.mValue);
    copyRawVec3(param->vertex_b, translate_1.mValue);
    botw::abi::tail_call<void>(kGetCommonFn, this, &param->common);
}

void ShapeParamObj::getCylinder(CylinderShapeParam* param) const {
    copyRawF32(param->radius, radius.mValue);
    copyRawF32(param->convex_radius, convex_radius.mValue);
    copyRawVec3(param->vertex_a, translate_0.mValue);
    copyRawVec3(param->vertex_b, translate_1.mValue);
    botw::abi::tail_call<void>(kGetCommonFn, this, &param->common);
}

void ShapeParamObj::getBox(BoxShapeParam* param) const {
    copyRawVec3(param->translate, translate_0.mValue);
    copyRawVec3(param->extents, translate_1.mValue);
    copyRawVec3(param->rotate, rotate.mValue);
    copyRawF32(param->convex_radius, convex_radius.mValue);
    botw::abi::tail_call<void>(kGetCommonFn, this, &param->common);
}

void ShapeParamObj::getPolytope(PolytopeShapeParam* param) const {
    param->vertex_num = static_cast<u16>(static_cast<s32>(vertex_num.mValue));
    botw::abi::tail_call<void>(kGetCommonFn, this, &param->common);
}

void ShapeParamObj::getCharacterPrism(CharacterPrismShapeParam* param) const {
    copyRawF32(param->radius, radius.mValue);
    copyRawF32(param->ring0_distance, translate_0.mValue.x);
    copyRawF32(param->ring1_distance, translate_0.mValue.y);
    copyRawF32(param->end_vertex_distance, translate_0.mValue.z);
    copyRawVec3(param->offset, translate_1.mValue);
    botw::abi::tail_call<void>(kGetCommonFn, this, &param->common);
}

BOTW_EXPORT(0x0389aa8c, &ShapeParamObj::construct);
BOTW_EXPORT(0x0389ba44, &ShapeParamObj::parse);
BOTW_EXPORT(0x0389bce0, &ShapeParamObj::getShapeType);
BOTW_EXPORT(0x0389c180, &ShapeParamObj::getSphere);
BOTW_EXPORT(0x0389c1a8, &ShapeParamObj::getCapsule);
BOTW_EXPORT(0x0389c1e8, &ShapeParamObj::getCylinder);
BOTW_EXPORT(0x0389c230, &ShapeParamObj::getBox);
BOTW_EXPORT(0x0389c288, &ShapeParamObj::getPolytope);
BOTW_EXPORT(0x0389c298, &ShapeParamObj::getCharacterPrism);

} // namespace ksys::phys
