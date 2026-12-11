// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryEnemyRestLifeRate.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtableView, mVtable, 0xe8);
#endif
} // namespace

s32 EnemyRestLifeRate::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorVtableView*>(static_cast<void*>(mActor));
    const u32 fn_life = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x2bcu);
    const auto* life_ptr = botw::abi::call<const be<s32>*>(fn_life, actor);
    const s32 life = life_ptr ? static_cast<s32>(*life_ptr) : 1;

    auto* actor2 = reinterpret_cast<ActorVtableView*>(static_cast<void*>(mActor));
    const u32 fn_max_life = *botw::guest_to_host<be<u32>>(actor2->mVtable.raw() + 0xf4u);
    const s32 max_life = botw::abi::call<s32>(fn_max_life, actor2);

    const f32 threshold = static_cast<f32>(max_life) * static_cast<f32>(*mCheckRate);
    return !(threshold > static_cast<f32>(life)) ? 1 : 0;
#else
    return 0;
#endif
}

void EnemyRestLifeRate::loadParams() { getDynamicParam(&mCheckRate, "CheckRate"); }

void EnemyRestLifeRate::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "CheckRate");
}

BOTW_EXPORT(0x02a886d8, &EnemyRestLifeRate::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a88794, void (EnemyRestLifeRate::*)(const evfl::QueryArg&),
                     &EnemyRestLifeRate::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a887d8, void (EnemyRestLifeRate::*)(), &EnemyRestLifeRate::loadParams);

} // namespace uking::query
