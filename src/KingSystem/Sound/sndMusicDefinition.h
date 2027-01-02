// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "utility/aglParameterIO.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::snd {

class MusicDefinition {
  public:
    struct MusicDefine {
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<sead::SafeString> category;
        agl::utl::Parameter<f32> volume;
        agl::utl::Parameter<bool> is_enable_weather_filter;
        agl::utl::Parameter<bool> is_indoor_ducking;
        bool is_event_bgm;
        BOTW_PAD(0x59, 0x03);
        agl::utl::ParameterObj param_obj;
    };
    BOTW_CHECK_SIZE(MusicDefine, 0x78);
    BOTW_CHECK_OFFSET(MusicDefine, name, 0x00);
    BOTW_CHECK_OFFSET(MusicDefine, category, 0x14);
    BOTW_CHECK_OFFSET(MusicDefine, volume, 0x28);
    BOTW_CHECK_OFFSET(MusicDefine, is_enable_weather_filter, 0x38);
    BOTW_CHECK_OFFSET(MusicDefine, is_indoor_ducking, 0x48);
    BOTW_CHECK_OFFSET(MusicDefine, is_event_bgm, 0x58);
    BOTW_CHECK_OFFSET(MusicDefine, param_obj, 0x5c);

    struct CategoryDefine {
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<u32> priority_value;
        agl::utl::ParameterObj param_obj;
    };
    BOTW_CHECK_SIZE(CategoryDefine, 0x40);
    BOTW_CHECK_OFFSET(CategoryDefine, name, 0x00);
    BOTW_CHECK_OFFSET(CategoryDefine, priority_value, 0x14);
    BOTW_CHECK_OFFSET(CategoryDefine, param_obj, 0x24);

    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;
    void doCreate_(u8* data, u32 file_size, sead::Heap* heap);

    BOTW_PAD(0x000, 0x014);
    agl::utl::IParameterIO mParamIO;
    sead::Buffer<MusicDefine> mMusicDefines;
    agl::utl::ParameterList mMusicList;
    be<s32> mEventBgmCount;
    sead::Buffer<CategoryDefine> mCategoryDefines;
    agl::utl::ParameterList mCategoryList;
};
BOTW_CHECK_SIZE(MusicDefinition, 0x1fc);
BOTW_CHECK_OFFSET(MusicDefinition, mParamIO, 0x014);
BOTW_CHECK_OFFSET(MusicDefinition, mMusicDefines, 0x1a0);
BOTW_CHECK_OFFSET(MusicDefinition, mMusicList, 0x1a8);
BOTW_CHECK_OFFSET(MusicDefinition, mEventBgmCount, 0x1cc);
BOTW_CHECK_OFFSET(MusicDefinition, mCategoryDefines, 0x1d0);
BOTW_CHECK_OFFSET(MusicDefinition, mCategoryList, 0x1d8);

} // namespace ksys::snd
