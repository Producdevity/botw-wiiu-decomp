#include "Game/Actor/AI/aiShutterFence.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

constexpr u32 kStartChildByName = 0x037b8798u;
constexpr u32 kActorIsFenceOpen = 0x0339a0d0u;
constexpr u32 kActorOnFenceOpened = 0x0339a10cu;
constexpr u32 kActorOnFenceClosed = 0x0339a138u;

constexpr u32 kEnterOpenState = 0x028a0d34u;
constexpr u32 kEnterCloseState = 0x028a0d44u;
constexpr u32 kPrepareTransition = 0x028a0e00u;
constexpr u32 kStartOpening = 0x028a0e6cu;
constexpr u32 kStartClosing = 0x028a0e7cu;
constexpr u32 kFinishOpening = 0x028a0e8cu;

} // namespace

void ShutterFence::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto& initial_child = fieldAt<sead::SafeString>(this, 0x28);
    const auto* actor = rawPtr(mActor);
    const u8 empty_ch = botw::global_at<u8, 0x10263a00u>();
    if (static_cast<u8>(*initial_child.cstr()) != empty_ch) {
        virtualCall<void>(&initial_child, 0x04u, 2);
        botw::abi::call<void>(kStartChildByName, this, initial_child.cstr(), 0u, 0u, 0u);
    }
    if (botw::abi::call<bool>(kActorIsFenceOpen, actor)) {
        botw::abi::call<void>(kEnterOpenState, this);
    } else {
        botw::abi::call<void>(kEnterCloseState, this);
    }
}

void ShutterFence::calc_() {
    const auto* actor = rawPtr(mActor);
    const auto* child = vcallGetCurrentChild();

    if (aiIsCurrentChildRaw(this, rodataStr<0x10152e78u>("CloseWait")) &&
        (aiIsChildChangeable(child) || aiIsChildFinished(child)) &&
        botw::abi::call<bool>(kActorIsFenceOpen, actor)) {
        botw::abi::call<void>(kPrepareTransition, this);
        botw::abi::call<void>(kStartOpening, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10152e8cu>("OpenWait")) &&
        (aiIsChildChangeable(child) || aiIsChildFinished(child)) &&
        !botw::abi::call<bool>(kActorIsFenceOpen, actor)) {
        botw::abi::call<void>(kPrepareTransition, this);
        botw::abi::call<void>(kStartClosing, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10152ea0u>("Close")) && aiIsChildFinished(child)) {
        botw::abi::call<void>(kActorOnFenceClosed, actor);
        botw::abi::call<void>(kEnterCloseState, this);
        return;
    }

    if ((aiIsCurrentChildRaw(this, rodataStr<0x10152eb0u>("PreOpen")) ||
         aiIsCurrentChildRaw(this, rodataStr<0x10152ec4u>("Open"))) &&
        aiIsChildFinished(child)) {
        botw::abi::call<void>(kActorOnFenceOpened, actor);
        botw::abi::call<void>(kFinishOpening, this);
    }
}

bool ShutterFence::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da58u, 0x1048da5cu, 0x10152e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152decu>>(type);
}

BOTW_EXPORT(0x028a0cd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a0d54, &ShutterFence::enter_);
BOTW_EXPORT(0x028a0e9c, &ShutterFence::calc_);
BOTW_EXPORT(0x028a1228, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a1264, &aiPostLeave);
BOTW_EXPORT(0x028a1270, &ShutterFence::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
