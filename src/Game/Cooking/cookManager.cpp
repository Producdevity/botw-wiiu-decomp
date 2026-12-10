// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Cooking/cookManager.h"

namespace uking {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHasMonsterExtract = 0x02db81ccu;
constexpr u32 kCookHandleMonsterExtract = 0x02db8354u;
constexpr u32 kCookHandleCrit = 0x02db85acu;
constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
constexpr u32 kGlobalRandomInstance = 0x1046c948u;
constexpr u32 kRandomGetU32 = 0x030c499cu;
#endif

} // namespace

void CookingMgr::cookCalcCritBoost(const IngredientArray& ingredients, CookItem& cook_item,
                                   const BoostArg* boost_arg) const {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(kHasMonsterExtract, this, &ingredients) != 0) {
        botw::abi::call<void>(kCookHandleMonsterExtract, this, &ingredients, &cook_item);
        return;
    }

    if (!boost_arg || boost_arg->always_boost == 0) {
        if (boost_arg && boost_arg->enable_random_boost == 0)
            return;

        s32 threshold = 0;
        s32 num_ingredients = 0;
        botw::GuestLocal<be<s32>> success_rate{0};

        for (s32 i = 0; i < NumIngredientsMax; ++i) {
            const Ingredient& ingredient = ingredients.mBuffer[i];
            if (!static_cast<const void*>(ingredient.arg))
                continue;

            ++num_ingredients;

            if (botw::abi::call<s32>(kByamlTryGetIntByKey, &ingredient.actor_data,
                                     success_rate.ptr(),
                                     botw::guest_rodata_cstr("cookSpiceBoostSuccessRate")) != 0) {
                const s32 rate = static_cast<s32>(*success_rate);
                if (rate > threshold)
                    threshold = rate;
            }
        }

        if (num_ingredients >= 1)
            threshold += static_cast<s32>(mIngredientNumSuccessRates[num_ingredients - 1]);

        void* rng = *botw::guest_to_host<gptr<void>>(kGlobalRandomInstance);
        const u32 rnd = botw::abi::call<u32>(kRandomGetU32, rng);
        const s32 roll = static_cast<s32>((static_cast<u64>(rnd) * 100u) >> 32);
        if (roll >= threshold)
            return;
    }

    botw::abi::call<void>(kCookHandleCrit, this, &ingredients, &cook_item);
#else
    (void)ingredients;
    (void)cook_item;
    (void)boost_arg;
#endif
}

BOTW_EXPORT(0x02db88bc, &CookingMgr::cookCalcCritBoost);

} // namespace uking
