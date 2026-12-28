// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace al {
class ByamlIter;
} // namespace al

namespace ksys::gdt {
struct FlagDebugData;
struct FlagProperties;
} // namespace ksys::gdt

namespace ksys::res {

class GameData {
  public:
    struct DebugData {
        sead::SafeString save_data_format{};
        be<s32> data_num{};
    };
    BOTW_CHECK_SIZE(DebugData, 0x0c);
    BOTW_CHECK_OFFSET(DebugData, save_data_format, 0x00);
    BOTW_CHECK_OFFSET(DebugData, data_num, 0x08);

    static bool loadDebugData(DebugData* data, const al::ByamlIter& iter);
    static bool loadFlagProperties(gdt::FlagProperties* properties, const al::ByamlIter& iter);
};

} // namespace ksys::res
