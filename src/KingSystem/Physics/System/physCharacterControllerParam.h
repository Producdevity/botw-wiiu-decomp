// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterList.h"
#include "utility/aglResParameter.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

struct ShapeParamObj;

struct CharacterControllerParam : public agl::utl::ParameterList {
    struct Form : public agl::utl::ParameterList {
        static constexpr u32 kVtable = 0x1032ec64u;
        static constexpr u32 kHeaderObjVtable = 0x1032e7a0u;
        static constexpr u32 kParamS32Vtable = 0x1032e4d0u;
        static constexpr u32 kParamFixedStrVtable = 0x1032e680u;
        static constexpr u32 kTempFixedStrVtable = 0x1032e338u;
        static constexpr u32 kValueFixedStrVtable = 0x1032e368u;
        static constexpr u32 kFormatFixedStrFn = 0x03898cb4u;

        static Form* construct(Form* self);
        bool parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap);

        agl::utl::ParameterObj form_header_obj;
        agl::utl::Parameter<s32> shape_num;
        agl::utl::Parameter<sead::FixedSafeString<32>> form_type;
        sead::Buffer<ShapeParamObj> shape_params;
    };
    BOTW_CHECK_SIZE(Form, 0x90);
    BOTW_CHECK_OFFSET(Form, form_header_obj, 0x24);
    BOTW_CHECK_OFFSET(Form, shape_num, 0x40);
    BOTW_CHECK_OFFSET(Form, form_type, 0x50);
    BOTW_CHECK_OFFSET(Form, shape_params, 0x88);

    static constexpr u32 kCtor = 0x03896190u;
    static constexpr u32 kFormatFixedStrFn = 0x03898cb4u;

    static CharacterControllerParam* construct(CharacterControllerParam* self);
    bool parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap);

    BOTW_PAD(0x24, 0x04);
    agl::utl::ParameterObj obj;
    BOTW_PAD(0x44, 0x3c);
    be<s32> form_num;
    BOTW_PAD(0x84, 0x274);
    sead::Buffer<Form> forms;
};
BOTW_CHECK_SIZE(CharacterControllerParam, 0x300);
BOTW_CHECK_OFFSET(CharacterControllerParam, obj, 0x28);
BOTW_CHECK_OFFSET(CharacterControllerParam, form_num, 0x80);
BOTW_CHECK_OFFSET(CharacterControllerParam, forms, 0x2f8);

} // namespace ksys::phys
