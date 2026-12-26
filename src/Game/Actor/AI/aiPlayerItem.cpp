#include "Game/Actor/AI/aiPlayerItem.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/Player/playerHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool PlayerItem::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490208u, 0x104911b0u, 0x101df698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df678u>>(type);
}

void PlayerItem::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kIsPending = 0x037b7cacu;
    constexpr u32 kChangeChildByIdx = 0x037b7e9cu;
    constexpr u32 kChangeChildByName = 0x037b8284u;
    constexpr u32 kMagnetGlove = 0x101df6a8u;
    (void)params;
    if (botw::abi::call<u32>(kIsPending, this) != 0u) {
        botw::abi::call<void>(kChangeChildByIdx, this, static_cast<u16>(mPendingChildIdx), nullptr);
    } else if (player::isRuneSelected(detail::ptrOf(mActor), player::Rune::MagnetGlove)) {
        botw::abi::call<void>(kChangeChildByName, this, detail::globalPtr<const char>(kMagnetGlove),
                              nullptr);
    }
}

void PlayerItem::calc_() {
    constexpr u32 kGetReservedChild = 0x037b84ecu;
    constexpr u32 kChangeChild = 0x02d064ecu;
    constexpr u32 kMagnetGlove = 0x101df6c4u;
    if (botw::abi::call<u32>(kGetReservedChild, this) == 0u &&
        player::isRuneSelected(detail::ptrOf(mActor), player::Rune::MagnetGlove) &&
        isOtherChild(*this, kMagnetGlove)) {
        botw::abi::call<void>(kChangeChild, this, detail::globalPtr<const char>(kMagnetGlove),
                              nullptr);
    }
}

BOTW_EXPORT(0x02d062b0, (&constructAiZero<PlayerItem, kAiCtor, 0x101df6f4u>));
BOTW_EXPORT(0x02d068a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d068e4, &aiPostLeave);
BOTW_EXPORT(0x02d068f0, &PlayerItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d069ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d0639c, &PlayerItem::enter_);
BOTW_EXPORT(0x02d064f0, &PlayerItem::calc_);

} // namespace uking::ai
