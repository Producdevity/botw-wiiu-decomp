// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

class Recipe : public ParamIOResource {
  public:
    struct Item {
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<s32> num;
    };
    BOTW_CHECK_SIZE(Item, 0x24);

    struct Table {
        agl::utl::ParameterObj obj;
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<s32> column_num;
        sead::Buffer<Item> items;
    };
    BOTW_CHECK_SIZE(Table, 0x48);
    BOTW_CHECK_OFFSET(Table, column_num, 0x30);
    BOTW_CHECK_OFFSET(Table, items, 0x40);

    void parseTable_(const be<s32>& table_idx);

    agl::utl::ParameterObj mObj;
    agl::utl::Parameter<s32> mTableNum;
    sead::Buffer<void*> mUnused;
    sead::Buffer<Table> mTables;
};
BOTW_CHECK_SIZE(Recipe, 0x27c);
BOTW_CHECK_OFFSET(Recipe, mTables, 0x274);

} // namespace ksys::res
