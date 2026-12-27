// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actInfoData.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace uking {

struct CookIngredient {
    sead::FixedSafeString<64> name;
    be<s32> count;
};
BOTW_CHECK_SIZE(CookIngredient, 0x50);
BOTW_CHECK_OFFSET(CookIngredient, count, 0x4c);

struct CookArg {
    CookIngredient ingredients[5];
};
BOTW_CHECK_SIZE(CookArg, 0x190);

enum class CookEffectId : s32 {
    None = -1,
    LifeRecover = 1,
    LifeMaxUp = 2,
    ResistHot = 4,
    ResistCold = 5,
    ResistElectric = 6,
    AttackUp = 10,
    DefenseUp = 11,
    Quietness = 12,
    MovingSpeed = 13,
    GutsRecover = 14,
    ExGutsMaxUp = 15,
    Fireproof = 16,
};

struct CookItem {
    void reset();

    sead::FixedSafeString<64> actor_name;
    sead::FixedSafeString<64> ingredients[5];
    be<f32> life_recover;
    be<s32> effect_time;
    be<s32> sell_price;
    be<CookEffectId> effect_id;
    be<f32> vitality_boost;
    be<bool> is_crit;
    BOTW_PAD(0x1dd, 3);
};
BOTW_CHECK_SIZE(CookItem, 0x1e0);
BOTW_CHECK_OFFSET(CookItem, life_recover, 0x1c8);
BOTW_CHECK_OFFSET(CookItem, effect_time, 0x1cc);
BOTW_CHECK_OFFSET(CookItem, sell_price, 0x1d0);
BOTW_CHECK_OFFSET(CookItem, effect_id, 0x1d4);
BOTW_CHECK_OFFSET(CookItem, vitality_boost, 0x1d8);
BOTW_CHECK_OFFSET(CookItem, is_crit, 0x1dc);

class CookingMgr {
  public:
    static constexpr s32 NumIngredientsMax = 5;
    static constexpr s32 NumEffects = 13;
    static constexpr s32 NumEffectSlots = 17;

    struct CookingEffectEntry {
        be<s32> boost_time;
        be<s32> max;
        be<s32> min;
        be<f32> multiplier;
        be<s32> ssa;
    };
    BOTW_CHECK_SIZE(CookingEffectEntry, 0x14);
    BOTW_CHECK_OFFSET(CookingEffectEntry, max, 0x04);
    BOTW_CHECK_OFFSET(CookingEffectEntry, min, 0x08);
    BOTW_CHECK_OFFSET(CookingEffectEntry, multiplier, 0x0c);
    BOTW_CHECK_OFFSET(CookingEffectEntry, ssa, 0x10);

    struct Ingredient {
        be<u32> name_hash;
        gptr<const CookIngredient> arg;
        be<bool> used_in_recipe;
        BOTW_PAD(0x09, 3);
        al::ByamlIter actor_data;
    };
    BOTW_CHECK_SIZE(Ingredient, 0x14);
    BOTW_CHECK_OFFSET(Ingredient, arg, 0x04);
    BOTW_CHECK_OFFSET(Ingredient, actor_data, 0x0c);

    struct IngredientArray {
        Ingredient mBuffer[NumIngredientsMax];
    };
    BOTW_CHECK_SIZE(IngredientArray, 0x64);

    struct BoostArg {
        u8 always_boost;
        u8 enable_random_boost;
    };
    BOTW_CHECK_SIZE(BoostArg, 0x02);

    void init(sead::Heap* heap);
    bool cook(const CookArg& arg, CookItem& cook_item, const BoostArg* boost_arg);
    void cookFail(CookItem& cook_item);
    void cookHandleMonsterExtract(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookHandleCrit(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcCritBoost(const IngredientArray& ingredients, CookItem& cook_item,
                           const BoostArg* boost_arg) const;
    void cookCalcSpiceBoost(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcItemPrice(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcIngredientsBoost(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcRecipeBoost(const al::ByamlIter& recipe_iter, CookItem& cook_item) const;
    void cookAdjustItem(CookItem& cook_item) const;

    bool findIngredientByName(IngredientArray& ingredients, u32 name_hash,
                              s32 num_ingredients) const;
    bool findIngredientByTag(IngredientArray& ingredients, u32 tag_hash, s32 num_ingredients) const;
    bool isMedicine(const CookItem& cook_item) const;
    bool isCookFailure(const CookItem& cook_item) const;
    bool hasMonsterExtract(const IngredientArray& ingredients) const;

    CookEffectId getCookEffectId(u32 name_hash) const;
    CookEffectId getCookEffectIdFromTreeMap(u32 name_hash) const;
    CookEffectId getCookEffectIdByName(const sead::SafeString& effect_name) const;

  protected:
    const CookingEffectEntry& getCookingEffectEntry(CookEffectId id) const {
        const u32 idx = static_cast<u32>(id);
        return mCookingEffectEntries[idx < static_cast<u32>(NumEffectSlots) ? idx : 0u];
    }

    struct EffectTreeMapNode {
        BOTW_PAD(0x00, 0x14);
        be<CookEffectId> value;
    };
    BOTW_CHECK_OFFSET(EffectTreeMapNode, value, 0x14);

    struct EffectTreeMap {
        gptr<EffectTreeMapNode> root;
        gptr<EffectTreeMapNode> free_list;
        be<u32> alloc_ptr_or_unused;
        be<s32> size;
        be<s32> capacity;
    };
    BOTW_CHECK_SIZE(EffectTreeMap, 0x14);

    BOTW_PAD(0x00, 0x10);
    gptr<al::ByamlIter> mConfig;
    BOTW_PAD(0x14, 0x30);
    sead::FixedSafeString<64> mFailActorName;
    sead::FixedSafeString<64> mFairyTonicName;
    sead::FixedSafeString<64> mMonsterExtractName;
    be<u32> mFailActorNameHash;
    be<u32> mFairyTonicNameHash;
    be<u32> mMonsterExtractNameHash;
    be<f32> mLifeRecoverMultiplier;
    be<f32> mFailActorLifeRecoverMultiplier;
    be<s32> mFailActorLifeRecover;
    be<s32> mStoneFoodActorLifeRecover;
    be<s32> mCritEffectTime;
    CookingEffectEntry mCookingEffectEntries[NumEffectSlots];
    be<f32> mIngredientNumMultipliers[NumIngredientsMax];
    be<s32> mIngredientNumSuccessRates[NumIngredientsMax];
    CookItem mCookItem;
    EffectTreeMap mCookingEffectNameIdMap;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CookingMgr, mConfig, 0x10);
        BOTW_CHECK_OFFSET(CookingMgr, mFailActorName, 0x44);
        BOTW_CHECK_OFFSET(CookingMgr, mFairyTonicName, 0x90);
        BOTW_CHECK_OFFSET(CookingMgr, mMonsterExtractName, 0xdc);
        BOTW_CHECK_OFFSET(CookingMgr, mLifeRecoverMultiplier, 0x134);
        BOTW_CHECK_OFFSET(CookingMgr, mFailActorLifeRecoverMultiplier, 0x138);
        BOTW_CHECK_OFFSET(CookingMgr, mFailActorLifeRecover, 0x13c);
        BOTW_CHECK_OFFSET(CookingMgr, mStoneFoodActorLifeRecover, 0x140);
        BOTW_CHECK_OFFSET(CookingMgr, mCritEffectTime, 0x144);
        BOTW_CHECK_OFFSET(CookingMgr, mCookingEffectEntries, 0x148);
        BOTW_CHECK_OFFSET(CookingMgr, mIngredientNumMultipliers, 0x29c);
        BOTW_CHECK_OFFSET(CookingMgr, mIngredientNumSuccessRates, 0x2b0);
        BOTW_CHECK_OFFSET(CookingMgr, mCookItem, 0x2c4);
        BOTW_CHECK_OFFSET(CookingMgr, mCookingEffectNameIdMap, 0x4a4);
    }
};

} // namespace uking
