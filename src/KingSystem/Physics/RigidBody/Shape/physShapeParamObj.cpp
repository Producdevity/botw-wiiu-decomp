// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/RigidBody/Shape/physShapeParamObj.h"

#include <cstring>

namespace ksys::phys {

namespace {

inline void copyRawF32(be<f32>& dst, const be<f32>& src) {
    dst = static_cast<f32>(static_cast<f64>(static_cast<f32>(src)));
}

inline void copyRawVec3(sead::Vector3f& dst, const sead::Vector3f& src) {
    copyRawF32(dst.x, src.x);
    copyRawF32(dst.y, src.y);
    copyRawF32(dst.z, src.z);
}

} // namespace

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

BOTW_EXPORT(0x0389ba44, &ShapeParamObj::parse);
BOTW_EXPORT(0x0389c180, &ShapeParamObj::getSphere);
BOTW_EXPORT(0x0389c1a8, &ShapeParamObj::getCapsule);
BOTW_EXPORT(0x0389c1e8, &ShapeParamObj::getCylinder);
BOTW_EXPORT(0x0389c230, &ShapeParamObj::getBox);
BOTW_EXPORT(0x0389c288, &ShapeParamObj::getPolytope);
BOTW_EXPORT(0x0389c298, &ShapeParamObj::getCharacterPrism);

} // namespace ksys::phys
