// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

class Shop : public ParamIOResource {
  public:
    struct Item {
        agl::utl::Parameter<s32> sort_value;
        agl::utl::Parameter<sead::SafeString> name;
        agl::utl::Parameter<s32> num_stock;
        agl::utl::Parameter<s32> price_adjustment;
        agl::utl::Parameter<bool> demo_flag;
        agl::utl::Parameter<s32> price;
    };
    BOTW_CHECK_SIZE(Item, 0x64);
    BOTW_CHECK_OFFSET(Item, name, 0x10);
    BOTW_CHECK_OFFSET(Item, num_stock, 0x24);
    BOTW_CHECK_OFFSET(Item, price_adjustment, 0x34);
    BOTW_CHECK_OFFSET(Item, demo_flag, 0x44);
    BOTW_CHECK_OFFSET(Item, price, 0x54);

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
BOTW_CHECK_SIZE(Shop, 0x27c);
BOTW_CHECK_OFFSET(Shop, mTables, 0x274);

} // namespace ksys::res
