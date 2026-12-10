// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actInfoData.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace uking {

struct CookArg;
struct CookIngredient;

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

    void cookCalcCritBoost(const IngredientArray& ingredients, CookItem& cook_item,
                           const BoostArg* boost_arg) const;

  protected:
    BOTW_PAD(0x00, 0x2b0);
    be<s32> mIngredientNumSuccessRates[NumIngredientsMax];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CookingMgr, mIngredientNumSuccessRates, 0x2b0);
    }
};

} // namespace uking
