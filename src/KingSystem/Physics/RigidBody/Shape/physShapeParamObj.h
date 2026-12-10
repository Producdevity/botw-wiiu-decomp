// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "utility/aglParameter.h"

namespace agl::utl {
struct ResParameterObj {
    gptr<const void> mData;
};
BOTW_CHECK_SIZE(ResParameterObj, 4);
} // namespace agl::utl

namespace sead {
class Heap;
}

namespace ksys::phys {

struct CommonShapeParam {
    be<s32> material;
    gptr<const char> sub_material;
    be<s32> floor_code;
    be<s32> wall_code;
    u8 item_code_disable_stick;
    BOTW_PAD(0x11, 0x03);
};
BOTW_CHECK_SIZE(CommonShapeParam, 0x14);

struct SphereShapeParam {
    sead::Vector3f translate;
    be<f32> radius;
    CommonShapeParam common;
};
BOTW_CHECK_OFFSET(SphereShapeParam, common, 0x10);

struct CapsuleShapeParam {
    sead::Vector3f vertex_a;
    sead::Vector3f vertex_b;
    be<f32> radius;
    CommonShapeParam common;
};
BOTW_CHECK_OFFSET(CapsuleShapeParam, common, 0x1c);

struct CylinderShapeParam {
    sead::Vector3f vertex_a;
    be<f32> radius;
    sead::Vector3f vertex_b;
    be<f32> convex_radius;
    CommonShapeParam common;
};
BOTW_CHECK_OFFSET(CylinderShapeParam, common, 0x20);

struct BoxShapeParam {
    sead::Vector3f extents;
    sead::Vector3f translate;
    sead::Vector3f rotate;
    be<f32> convex_radius;
    CommonShapeParam common;
};
BOTW_CHECK_OFFSET(BoxShapeParam, common, 0x28);

struct PolytopeShapeParam {
    be<u16> vertex_num;
    BOTW_PAD(0x02, 0x02);
    CommonShapeParam common;
};
BOTW_CHECK_OFFSET(PolytopeShapeParam, common, 0x04);

struct CharacterPrismShapeParam {
    be<f32> radius;
    be<f32> ring0_distance;
    be<f32> ring1_distance;
    be<f32> end_vertex_distance;
    sead::Vector3f offset;
    CommonShapeParam common;
};
BOTW_CHECK_OFFSET(CharacterPrismShapeParam, common, 0x1c);

struct ShapeParamObj : public agl::utl::IParameterObj {
    static constexpr u32 kGetCommonFn = 0x0389c104u;
    static constexpr u32 kApplyResParamObjFn = 0x03ad51fcu;
    static constexpr u32 kHeapMgrPtr = 0x1046c8b0u;
    static constexpr u32 kFindContainHeapFn = 0x030a9eb8u;
    static constexpr u32 kGetCurrentHeapFn = 0x030aa1acu;
    static constexpr u32 kFormatVertexNameFn = 0x0389c2d8u;
    static constexpr u32 kParamVec3Vtable = 0x1032f264u;

    bool parse(const agl::utl::ResParameterObj& res_obj, sead::Heap* heap);

    void getSphere(SphereShapeParam* param) const;
    void getCapsule(CapsuleShapeParam* param) const;
    void getCylinder(CylinderShapeParam* param) const;
    void getBox(BoxShapeParam* param) const;
    void getPolytope(PolytopeShapeParam* param) const;
    void getCharacterPrism(CharacterPrismShapeParam* param) const;

    agl::utl::Parameter<sead::FixedSafeString<32>> shape_type;
    agl::utl::Parameter<f32> radius;
    agl::utl::Parameter<f32> convex_radius;
    agl::utl::Parameter<sead::Vector3f> translate_0;
    agl::utl::Parameter<sead::Vector3f> translate_1;
    agl::utl::Parameter<sead::Vector3f> rotate;
    agl::utl::Parameter<s32> vertex_num;
    sead::Buffer<agl::utl::Parameter<sead::Vector3f>> vertices;
    agl::utl::Parameter<sead::FixedSafeString<32>> material;
    agl::utl::Parameter<sead::FixedSafeString<32>> sub_material;
    agl::utl::Parameter<sead::FixedSafeString<32>> wall_code;
    agl::utl::Parameter<sead::FixedSafeString<32>> floor_code;
    agl::utl::Parameter<bool> item_code_disable_stick;
};
BOTW_CHECK_SIZE(ShapeParamObj, 0x1c4);
BOTW_CHECK_OFFSET(ShapeParamObj, radius, 0x54);
BOTW_CHECK_OFFSET(ShapeParamObj, translate_0, 0x74);
BOTW_CHECK_OFFSET(ShapeParamObj, translate_1, 0x8c);
BOTW_CHECK_OFFSET(ShapeParamObj, rotate, 0xa4);
BOTW_CHECK_OFFSET(ShapeParamObj, vertex_num, 0xbc);
BOTW_CHECK_OFFSET(ShapeParamObj, vertices, 0xcc);
BOTW_CHECK_OFFSET(ShapeParamObj, material, 0xd4);
BOTW_CHECK_OFFSET(ShapeParamObj, item_code_disable_stick, 0x1b4);

} // namespace ksys::phys
