// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "resource/seadResource.h"
#include "utility/aglParameterIO.h"

namespace ksys::phys {

static constexpr u32 kSupportBoneParamS32Vtable = 0x10340158u;
static constexpr u32 kSupportBoneParamVec3Vtable = 0x103401e8u;
static constexpr u32 kSupportBoneParamQuatVtable = 0x10340278u;

struct SupportBoneBaseBone : public PhysParameterObj {
    SupportBoneBaseBone();

    agl::utl::Parameter<s32> bone;
    agl::utl::Parameter<sead::Vector3f> aim;
    agl::utl::Parameter<sead::Vector3f> up;
    agl::utl::Parameter<s32> space;
    agl::utl::Parameter<sead::Quatf> base_rotate;
    agl::utl::Parameter<sead::Vector3f> base_translate;
    BOTW_PAD(0xa0, 0x1c);
};
BOTW_CHECK_SIZE(SupportBoneBaseBone, 0xbc);

struct SupportBoneEntry : public SupportBoneBaseBone {
    SupportBoneEntry();

    agl::utl::Parameter<s32> bendH;
    agl::utl::Parameter<s32> bendV;
    agl::utl::Parameter<s32> roll;
    agl::utl::Parameter<s32> translateX;
    agl::utl::Parameter<s32> translateY;
    agl::utl::Parameter<s32> translateZ;
};
BOTW_CHECK_SIZE(SupportBoneEntry, 0x11c);

template <typename T> struct SupportBoneSection {
    SupportBoneSection() : list(agl::utl::IParameterList::NoInitTag{}) {}

    agl::utl::ParameterBase num_param;
    be<s32> num;
    agl::utl::IParameterList list;
    sead::Buffer<T> items;
};
BOTW_CHECK_SIZE(SupportBoneSection<u8>, 0x3c);
BOTW_CHECK_OFFSET(SupportBoneSection<u8>, num, 0x0c);
BOTW_CHECK_OFFSET(SupportBoneSection<u8>, list, 0x10);
BOTW_CHECK_OFFSET(SupportBoneSection<u8>, items, 0x34);

class SupportBoneResource : public sead::DirectResource {
  public:
    static SupportBoneResource* construct(SupportBoneResource* self);
    bool init(const agl::utl::ResParameterArchive& archive, sead::Heap* heap);

  protected:
    agl::utl::IParameterIO mParamIO;
    agl::utl::IParameterObj mHeaderObj;
    agl::utl::ParameterList mParamList;
    SupportBoneSection<u8> mBoneList;
    SupportBoneSection<u8> mSection1;
    SupportBoneSection<u8> mSection2;
    SupportBoneSection<u8> mSection3;
    SupportBoneSection<u8> mSection4;
    SupportBoneSection<SupportBoneBaseBone> mBaseBones;
    SupportBoneSection<SupportBoneEntry> mEntries;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SupportBoneResource, mParamIO, 0x14);
        BOTW_CHECK_OFFSET(SupportBoneResource, mHeaderObj, 0x1a0);
        BOTW_CHECK_OFFSET(SupportBoneResource, mParamList, 0x1bc);
        BOTW_CHECK_OFFSET(SupportBoneResource, mBoneList, 0x1e0);
        BOTW_CHECK_OFFSET(SupportBoneResource, mSection1, 0x21c);
        BOTW_CHECK_OFFSET(SupportBoneResource, mSection2, 0x258);
        BOTW_CHECK_OFFSET(SupportBoneResource, mSection3, 0x294);
        BOTW_CHECK_OFFSET(SupportBoneResource, mSection4, 0x2d0);
        BOTW_CHECK_OFFSET(SupportBoneResource, mBaseBones, 0x30c);
        BOTW_CHECK_OFFSET(SupportBoneResource, mEntries, 0x348);
    }
};
BOTW_CHECK_SIZE(SupportBoneResource, 0x384);

} // namespace ksys::phys
