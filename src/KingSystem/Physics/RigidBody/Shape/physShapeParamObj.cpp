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

BOTW_EXPORT(0x0389c180, &ShapeParamObj::getSphere);
BOTW_EXPORT(0x0389c1a8, &ShapeParamObj::getCapsule);
BOTW_EXPORT(0x0389c1e8, &ShapeParamObj::getCylinder);
BOTW_EXPORT(0x0389c230, &ShapeParamObj::getBox);
BOTW_EXPORT(0x0389c288, &ShapeParamObj::getPolytope);
BOTW_EXPORT(0x0389c298, &ShapeParamObj::getCharacterPrism);

} // namespace ksys::phys
