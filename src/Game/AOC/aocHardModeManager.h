// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

struct ActorLinkConstDataAccess {
    be<u8> mUnknown0;
    BOTW_PAD(0x01, 3);
    gptr<void> mProc;
    be<u8> mUnknown8;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkConstDataAccess, 0x0c);

} // namespace ksys::act

namespace ksys::map {

struct Object {
    BOTW_PAD(0x00, 0x06);
    be<u16> mFlags;
    BOTW_PAD(0x08, 0x42);
    be<u8> mHardModeFlags;
    BOTW_PAD(0x4b, 1);

    static constexpr u16 kFlagHasUniqueName = 0x0800u;
    static constexpr u8 kHardModeFlagDisableRankup = 0x08u;
};
BOTW_CHECK_OFFSET(Object, mFlags, 0x06);
BOTW_CHECK_OFFSET(Object, mHardModeFlags, 0x4a);

} // namespace ksys::map

namespace uking::aoc {

class HardModeManager {
  public:
    BOTW_PAD(0x00, 0xe0);
    sead::SafeString mMapType;
    BOTW_PAD(0xe8, 0x104);
    sead::SafeString mMapName;

    bool isTestOfStrengthShrine() const;
    bool rankUpEnemy(const sead::SafeString& actor_name, const ksys::map::Object& obj,
                     gptr<const char>* new_name) const;

    static bool
    shouldApplyMasterModeDamageMultiplier(const ksys::act::ActorLinkConstDataAccess& accessor);
};
BOTW_CHECK_OFFSET(HardModeManager, mMapType, 0xe0);
BOTW_CHECK_OFFSET(HardModeManager, mMapName, 0x1ec);

} // namespace uking::aoc
