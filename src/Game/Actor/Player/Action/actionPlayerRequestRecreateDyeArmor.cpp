// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRequestRecreateDyeArmor.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerRequestRecreateDyeArmor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffe4u, 0x10491084u, 0x101d6558u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d64d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d64c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d64b0u>>(type);
}

bool PlayerRequestRecreateDyeArmor::oneShot_() {
    constexpr u32 kDyeMgr = 0x10463708u;
    constexpr u32 kActorInfoData = 0x1046ca84u;
    constexpr u32 kFixedSafeStringVtable = 0x101d6510u;
    constexpr u32 kEmptyString = 0x10549fecu;
    constexpr u32 kHasTag = 0x0310e844u;
    constexpr u32 kDyeableTag = 0x216a3a63u;
    constexpr s32 kGetEquippedArmor = 0x884;
    constexpr s32 kGetArmorColor = 0x8b4;
    constexpr u32 kArmorSlotNum = 3;
    auto* dye_mgr = detail::readGlobalPtr(kDyeMgr);
    auto* player = actor::actorView(mActor);
    if (dye_mgr == nullptr || player == nullptr)
        return false;

    botw::GuestLocal<sead::FixedSafeString<64>> armor(kFixedSafeStringVtable);
    for (u32 slot = 0; slot < kArmorSlotNum; ++slot) {
        detail::vcallAt<void>(player, actor::ActorView::kVtableOffset, kGetEquippedArmor, slot,
                              armor.ptr());
        armor->callAssureTermination();
        if (botw::abi::call<u32>(kHasTag, detail::readGlobalPtr(kActorInfoData), armor->cstr(),
                                 kDyeableTag) != 0u) {
            const auto color =
                detail::vcallAt<u32>(player, actor::ActorView::kVtableOffset, kGetArmorColor, slot);
            botw::abi::call<void>(0x02a16288u, dye_mgr, armor.ptr(), color,
                                  detail::globalPtr<const sead::SafeString>(kEmptyString));
        }
    }
    return true;
}

BOTW_EXPORT(0x02cc2108, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc2734, &PlayerRequestRecreateDyeArmor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02cc20a4,
            &constructActionWithPad<PlayerRequestRecreateDyeArmor, 0x101d657cu, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cc215c, &PlayerRequestRecreateDyeArmor::oneShot_);

} // namespace uking::action
