// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBossBgmDamaged.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {

constexpr s32 kDamageVtableOffset = 0x1c;

bool isDamageType(void* damage, u32 type) {
    return detail::vcallAt<u32>(damage, kDamageVtableOffset, 0x4c, type) != 0u;
}

} // namespace

void BossBgmDamaged::calc() {
    auto* actor = actorView(mActor);
    auto* info = botw::abi::call<void*>(0x02b62bc8u, actor);
    if (info == nullptr)
        return;

    const s32 damage = detail::vcallAt<s32>(info, kDamageVtableOffset, 0x24);
    const s32 level = detail::vcallAt<s32>(info, kDamageVtableOffset, 0x44);
    if (damage <= 0 || level < 2)
        return;

    const bool is_strong = isDamageType(info, 7u) || isDamageType(info, 0u) ||
                           isDamageType(info, 1u) || isDamageType(info, 8u) ||
                           isDamageType(info, 12u);
    const auto* life =
        detail::vcallAt<const be<s32>*>(actorView(mActor), ActorView::kVtableOffset, 0x2bc);
    const bool is_dead = life != nullptr && static_cast<s32>(*life) <= 0;

    const u32 die_type = botw::abi::call<u32>(0x029b2008u, this);
    botw::GuestLocal<std::array<be<u32>, 2>> bgm_params;
    (*bgm_params)[0] = die_type;
    (*bgm_params)[1] = die_type;
    auto* bgm = detail::fieldPtr(detail::readGlobalPtr<void>(0x1046378cu), 0x338);
    botw::abi::call<void>(0x02a07270u, bgm, actorView(mActor), damage, is_strong, is_dead,
                          bgm_params.ptr());
}

BOTW_EXPORT(0x029b2038, &BossBgmDamaged::calc);

} // namespace uking::behavior
