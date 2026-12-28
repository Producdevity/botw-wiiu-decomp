// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

class Drop : public ParamIOResource {
  public:
    struct Item {
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<f32> probability;
    };
    BOTW_CHECK_SIZE(Item, 0x24);

    struct Table {
        agl::utl::ParameterObj obj;
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<s32> repeat_num_min;
        agl::utl::Parameter<s32> repeat_num_max;
        agl::utl::Parameter<s32> approach_type;
        agl::utl::Parameter<s32> occurrence_speed_type;
        agl::utl::Parameter<s32> column_num;
        sead::Buffer<Item> items;
    };
    BOTW_CHECK_SIZE(Table, 0x88);
    BOTW_CHECK_OFFSET(Table, name, 0x1c);
    BOTW_CHECK_OFFSET(Table, repeat_num_min, 0x30);
    BOTW_CHECK_OFFSET(Table, repeat_num_max, 0x40);
    BOTW_CHECK_OFFSET(Table, approach_type, 0x50);
    BOTW_CHECK_OFFSET(Table, occurrence_speed_type, 0x60);
    BOTW_CHECK_OFFSET(Table, column_num, 0x70);
    BOTW_CHECK_OFFSET(Table, items, 0x80);

    bool parse_(u8* data, u32 size, void* heap);
    void parseItems_(be<s32>& table_idx);

    agl::utl::ParameterObj mObj;
    agl::utl::Parameter<s32> mTableNum;
    sead::Buffer<void*> mUnused;
    sead::Buffer<Table> mTables;
};
BOTW_CHECK_SIZE(Drop, 0x27c);
BOTW_CHECK_OFFSET(Drop, mObj, 0x240);
BOTW_CHECK_OFFSET(Drop, mTableNum, 0x25c);
BOTW_CHECK_OFFSET(Drop, mTables, 0x274);

} // namespace ksys::res
