// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace al {
struct ByamlIter {
    gptr<const u8> mData;
    gptr<const u8> mRootNode;
};
BOTW_CHECK_SIZE(ByamlIter, 0x08);
} // namespace al

namespace ksys::act {

class InfoData {
  public:
    f32 getScale(const char* actor) const;
    f32 getTraverseDist(const char* actor) const;
    s32 getInstSize(const char* actor) const;
    bool getAAbbMinMax(const char* actor, sead::Vector3f* min, sead::Vector3f* max,
                       bool log_failure) const;
    f32 getAdjustedLookAtOffsetY(const char* actor) const;
    f32 getCursorOffsetY(const char* actor) const;
    static bool hasCapaciterParam(const al::ByamlIter& iter);
    bool getYLimitAlgorithm(const char** algorithm, const char* actor) const;
    f32 getBoundingForTraverse(const char* actor) const;
    bool isHasFar(const char* actor) const;
    bool getDrops(al::ByamlIter* iter, const char* actor) const;
    bool getSLinkAndELinkUsers(const char* actor, const char** slink, const char** elink) const;
    const char* getXLinkUser(const char* actor) const;
    u32 getBugMask(const char* actor) const;
    bool getVariationMatAnim(const char* actor, const char** name, f32* frame) const;
};

} // namespace ksys::act
