#include "Game/Actor/AI/aiPlayerGrab.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool PlayerGrab::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490204u, 0x104911acu, 0x101df480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df460u>>(type);
}

void PlayerGrab::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kHasReservedChild = 0x037b84ecu;
    constexpr u32 kPut = 0x101df4d4u;
    constexpr u32 kThrow = 0x101df4dcu;
    constexpr u32 kPrepare = 0x101df4e4u;
    constexpr u32 kLift = 0x101df4ecu;
    constexpr u32 kPlayerControl = 0x1046ce48u;
    constexpr u32 kStateLiftCancelled = 0x01800004u;
    constexpr u32 kPutButton = 0x11;
    constexpr s32 kIsHoldingObject = 0x901;
    constexpr s32 kPad = 0x1298;
    constexpr s32 kIsLiftReady = 0x63c;
    constexpr s32 kIsPutForced = 0x644;
    constexpr s32 kIsThrowDisabled = 0x65c;
    mIsPutByButton = 0;
    mIsPutForced = 0;
    if (botw::abi::call<u32>(kHasReservedChild, this) != 0u)
        return;
    auto* player = detail::ptrOf(mActor);
    u32 child = kPut;
    if (detail::readField<u8>(player, kIsHoldingObject) == 0u) {
        if (botw::abi::call<u32>(0x02d6b8f4u) == kStateLiftCancelled)
            botw::abi::call<void>(0x031729e8u, detail::readGlobalPtr(kPlayerControl), 0);
        child = detail::vcallAt<u32>(player, 0xe8, kIsLiftReady) != 0u ? kLift : kPrepare;
    } else if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(player, kPad), kPutButton) != 0u) {
        mIsPutByButton = 1;
    } else if (detail::vcallAt<u32>(player, 0xe8, kIsPutForced) != 0u) {
        mIsPutForced = 1;
    } else if (botw::abi::call<u32>(0x02d35928u, player) != 0u &&
               detail::vcallAt<u32>(player, 0xe8, kIsThrowDisabled) == 0u) {
        child = kThrow;
    }
    botw::abi::call<void>(0x02d05b60u, this, detail::globalPtr<const char>(child), nullptr);
}

BOTW_EXPORT(0x02d06148, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d06184, &aiPostLeave);
BOTW_EXPORT(0x02d06190, &PlayerGrab::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d0624c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d05b64, &PlayerGrab::enter_);

} // namespace uking::ai
