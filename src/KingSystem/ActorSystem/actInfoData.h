// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Utils/Byaml/Byaml.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys::act {

/// Times of the day and weathers in which an actor must not appear.
class InvalidConditions {
  public:
    void addTime(const sead::SafeString& name);
    void addWeather(const sead::SafeString& name);
    /// Checks the current conditions at a position.
    bool isInvalidAt(const sead::Vector3f& position) const;

  private:
    struct NameList {
        static constexpr u32 cMaxNames = 16;

        void add(const sead::SafeString& name);

        be<u32> mSize;
        sead::SafeString mNames[cMaxNames];
    };
    BOTW_CHECK_SIZE(NameList, 0x84);

    NameList mTimes;
    NameList mWeathers;
};
BOTW_CHECK_SIZE(InvalidConditions, 0x108);

class InfoData {
  public:
    struct Color4f {
        be<f32> r;
        be<f32> g;
        be<f32> b;
        be<f32> a;
    };
    BOTW_CHECK_SIZE(Color4f, 0x10);

    struct ModelInfo {
        sead::Vector3f baseScale;
        Color4f addColor;
        Color4f mulColor;
        gptr<const char> bfres;
        gptr<const char> mainModel;
    };
    BOTW_CHECK_SIZE(ModelInfo, 0x34);
    BOTW_CHECK_OFFSET(ModelInfo, bfres, 0x2c);
    BOTW_CHECK_OFFSET(ModelInfo, mainModel, 0x30);

    struct DebugEntry {
        BOTW_PAD(0x00, 0x4c);
        u8 used;
        BOTW_PAD(0x4d, 0x03);
    };
    BOTW_CHECK_SIZE(DebugEntry, 0x50);

    struct Locator {
        be<s32> type;
        sead::Vector3f pos;
        sead::Vector3f rot;
    };
    BOTW_CHECK_SIZE(Locator, 0x1c);

    struct Locators {
        be<s32> num;
        Locator locators[8];
    };
    BOTW_CHECK_OFFSET(Locators, locators, 0x04);

    struct RecipeItem {
        sead::FixedSafeString<64> name;
        be<s32> count;
    };
    BOTW_CHECK_SIZE(RecipeItem, 0x50);
    BOTW_CHECK_OFFSET(RecipeItem, count, 0x4c);

    struct RecipeInfo {
        be<s32> num;
        RecipeItem items[3];
    };
    BOTW_CHECK_SIZE(RecipeInfo, 0xf4);
    BOTW_CHECK_OFFSET(RecipeInfo, items, 0x04);

    void init(u8* data, sead::Heap* heap, sead::Heap* debug_heap);
    /// Finds the entry of an actor by the CRC32 hash of its name.
    bool getActorIter(al::ByamlIter* iter, const char* actor, bool log_failure) const;
    /// Checks whether an actor has a tag, which is given by the CRC32 hash of its name.
    bool hasTag(const al::ByamlIter& iter, u32 tag) const;
    void getInvalidConditions(const char* actor, InvalidConditions* conditions) const;
    bool logFailure(const sead::SafeString& actor) const;
    s32 getTerrainTextures(const char* actor, u8* out_textures) const;
    void getModelInfo(const char* actor, ModelInfo& info) const;
    void getRecipeInfo(const char* actor, RecipeInfo& info) const;
    void getHomeAreas(const char* actor, gptr<const char>* out_areas) const;
    void getLocators(const char* actor, Locators& info) const;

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

    BOTW_PAD(0x00, 0x10);
    gptr<al::ByamlIter> mRootIter;
    gptr<al::ByamlIter> mHashesIter;
    gptr<al::ByamlIter> mActorsIter;
    gptr<const u8> mHashesBytes;
    gptr<const be<u32>> mHashes;
    gptr<const u8> mActorsBytes;
    gptr<const be<u32>> mActorOffsets;
    be<s32> mTagsIdx;
    be<s32> mInvalidWeathersIdx;
    be<s32> mInvalidTimesIdx;
    be<s32> mSystemSameGroupActorNameIdx;
    be<s32> mNameIdx;
    be<s32> mProfileIdx;
    be<s32> mNumActors;
    gptr<DebugEntry> mDebugEntries;
    be<s32> mDebugEntryCount;
    gptr<sead::Heap> mDebugHeap;
};
BOTW_CHECK_SIZE(InfoData, 0x54);
BOTW_CHECK_OFFSET(InfoData, mRootIter, 0x10);
BOTW_CHECK_OFFSET(InfoData, mNumActors, 0x44);
BOTW_CHECK_OFFSET(InfoData, mDebugEntries, 0x48);
BOTW_CHECK_OFFSET(InfoData, mDebugHeap, 0x50);

} // namespace ksys::act
