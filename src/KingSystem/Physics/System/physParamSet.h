// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"
#include "utility/aglParameterList.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

struct RigidBodySetParam;
struct CharacterControllerParam;
struct ClothSetParam;
struct RagdollParam;
struct SupportBoneParam;
struct ContactInfoParam;
struct EdgeRigidBodySetParam;

struct ParamSetObj : public agl::utl::ParameterObj {
    ParamSetObj() {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(0x102ccb74u);
#endif
    }
};
BOTW_CHECK_SIZE(ParamSetObj, 0x1c);

struct ParamSet : public agl::utl::ParameterList {
    static constexpr u32 kVtable = 0x102cccd8u;
    static constexpr u32 kObjVtable = 0x102ccb74u;
    static constexpr u32 kParamBoolVtable = 0x102cca54u;
    static constexpr u32 kParamS32Vtable = 0x102ccae4u;

    ParamSet();

    static ParamSet* construct(ParamSet* self);
    RigidBodySetParam* getRigidBodySet(s32 idx);
    bool doParse(agl::utl::IParameterList* parent, const agl::utl::ResParameterArchive& archive,
                 sead::Heap* heap);

    sead::Buffer<RigidBodySetParam> rigid_body_sets{};
    gptr<CharacterControllerParam> character_controller{};
    gptr<ClothSetParam> cloth_set{};
    gptr<RagdollParam> ragdoll{};
    gptr<SupportBoneParam> support_bone{};
    gptr<ContactInfoParam> contact_info{};
    gptr<EdgeRigidBodySetParam> edge_rigid_body_set{};

    ParamSetObj obj;
    agl::utl::Parameter<s32> use_rigid_body_set_num;
    agl::utl::Parameter<bool> use_character_controller;
    agl::utl::Parameter<bool> use_ragdoll;
    agl::utl::Parameter<bool> use_support_bone;
    agl::utl::Parameter<bool> use_cloth;
    agl::utl::Parameter<bool> use_contact_info;
    agl::utl::Parameter<bool> use_system_group_handler;
    agl::utl::Parameter<s32> use_edge_rigid_body_num;
    be<s32> num_rigid_bodies_with_link_matrix{0};
};
BOTW_CHECK_SIZE(ParamSet, 0xe4);
BOTW_CHECK_OFFSET(ParamSet, rigid_body_sets, 0x24);
BOTW_CHECK_OFFSET(ParamSet, character_controller, 0x2c);
BOTW_CHECK_OFFSET(ParamSet, cloth_set, 0x30);
BOTW_CHECK_OFFSET(ParamSet, ragdoll, 0x34);
BOTW_CHECK_OFFSET(ParamSet, support_bone, 0x38);
BOTW_CHECK_OFFSET(ParamSet, contact_info, 0x3c);
BOTW_CHECK_OFFSET(ParamSet, edge_rigid_body_set, 0x40);
BOTW_CHECK_OFFSET(ParamSet, obj, 0x44);
BOTW_CHECK_OFFSET(ParamSet, use_rigid_body_set_num, 0x60);
BOTW_CHECK_OFFSET(ParamSet, use_character_controller, 0x70);
BOTW_CHECK_OFFSET(ParamSet, use_ragdoll, 0x80);
BOTW_CHECK_OFFSET(ParamSet, use_support_bone, 0x90);
BOTW_CHECK_OFFSET(ParamSet, use_cloth, 0xa0);
BOTW_CHECK_OFFSET(ParamSet, use_contact_info, 0xb0);
BOTW_CHECK_OFFSET(ParamSet, use_system_group_handler, 0xc0);
BOTW_CHECK_OFFSET(ParamSet, use_edge_rigid_body_num, 0xd0);
BOTW_CHECK_OFFSET(ParamSet, num_rigid_bodies_with_link_matrix, 0xe0);

} // namespace ksys::phys
