// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"

namespace gsys {

class ModelSceneConfigList;

class ModelSceneConfig {
  public:
    static constexpr s32 cConfig_Max = 32;

    struct EnvObjSetTemplate : public agl::utl::IParameterObj {
        static constexpr u32 kVtable = 0x1034da00u;
        static constexpr u32 kParamBoolVtable = 0x1034d610u;
        static constexpr u32 kParamIntVtable = 0x1034d6a0u;
        static constexpr u32 kParamFixedStr32Vtable = 0x1034d8e0u;
        static constexpr u32 kFixedStr32BaseVtable = 0x1034c928u;
        static constexpr u32 kFixedStr32Vtable = 0x1034c958u;

        EnvObjSetTemplate* construct();

        agl::utl::Parameter<bool> enable;
        agl::utl::Parameter<s32> num;
        agl::utl::Parameter<s32> ambient_light_num;
        agl::utl::Parameter<s32> directional_light_num;
        agl::utl::Parameter<s32> hemisphere_light_num;
        agl::utl::Parameter<s32> fog_num;
        agl::utl::Parameter<s32> light_map_obj_num;
        agl::utl::Parameter<sead::FixedSafeString<32>> template_name;
    };

    BOTW_PAD(0x0000, 0x09a4);
    gptr<ModelSceneConfigList> mpConfigList;
    BOTW_PAD(0x09a8, 0x0f98);
};
BOTW_CHECK_SIZE(ModelSceneConfig::EnvObjSetTemplate, 0xc4);
BOTW_CHECK_OFFSET(ModelSceneConfig::EnvObjSetTemplate, enable, 0x1c);
BOTW_CHECK_OFFSET(ModelSceneConfig::EnvObjSetTemplate, template_name, 0x8c);
BOTW_CHECK_SIZE(ModelSceneConfig, 0x1940);
BOTW_CHECK_OFFSET(ModelSceneConfig, mpConfigList, 0x9a4);

class ModelSceneConfigList {
  public:
    static constexpr u32 kHostIONodeBaseVtable = 0x1034c918u;
    static constexpr u32 kHostIONodeVtable = 0x10350120u;
    static constexpr u32 kParamIOVtable = 0x10350150u;

    struct EnvObjSetTemplateList : public agl::utl::IParameterList {
        EnvObjSetTemplateList() : agl::utl::IParameterList(NoInitTag{}) {}

        be<bool> mSkipRead;
        BOTW_PAD(0x25, 0x03);
    };

    ModelSceneConfigList* construct();

#if BOTW_GUEST_LAYOUT
    gptr<const void> mHostIONodeVtable;
#endif
    agl::utl::IParameterIO mParamIO;
    agl::utl::IParameterObj mNameArrayObj;
    EnvObjSetTemplateList mEnvObjSetTemplateList;
    ModelSceneConfig mConfigs[ModelSceneConfig::cConfig_Max];
    agl::utl::Parameter<sead::FixedSafeString<32>> mConfigNames[ModelSceneConfig::cConfig_Max];
    ModelSceneConfig::EnvObjSetTemplate mEnvObjSetTemplates[8];
    be<s32> mCurrentConfigIndex;
    be<bool> mNeedReload;
    BOTW_PAD(0x336f9, 0x03);
    gptr<const void> mResource;
};
BOTW_CHECK_SIZE(ModelSceneConfigList::EnvObjSetTemplateList, 0x28);
BOTW_CHECK_SIZE(ModelSceneConfigList, 0x33700);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mNameArrayObj, 0x190);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mEnvObjSetTemplateList, 0x1ac);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mConfigs, 0x1d4);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mConfigNames, 0x329d4);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mEnvObjSetTemplates, 0x330d4);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mCurrentConfigIndex, 0x336f4);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mNeedReload, 0x336f8);
BOTW_CHECK_OFFSET(ModelSceneConfigList, mResource, 0x336fc);

} // namespace gsys
