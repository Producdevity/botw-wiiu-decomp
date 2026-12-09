// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkBattleRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using WolfLinkActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10488100u, 0x10488104u, 0x10174fd8u>;

constexpr u32 kActorVptrOffset = 0xE8;
constexpr u32 kWolfLinkActorOffset = 0x38;
constexpr u32 kWolfLinkFlag0Offset = 0x3C;
constexpr u32 kWolfLinkFlag1Offset = 0x3D;

constexpr u32 kWolfLinkCooldownOffset = 0x9FC;
constexpr u32 kWolfLinkSlot6FloatOffset = 0xF08; // 0xEB8 + 6 * 12 + 8

constexpr u32 kResetState = 0x0298c694u;
constexpr u32 kCheckTargetA = 0x0298c850u;
constexpr u32 kCheckTargetB = 0x0298c9ccu;
constexpr u32 kCheckTargetC = 0x0298ca64u;
constexpr u32 kSetupBattle = 0x0298caacu;
constexpr u32 kStartInitialChild = 0x0298cadcu;
constexpr u32 kStartFallbackChild = 0x0298cb8cu;
constexpr u32 kHasChild = 0x030e9a80u;

} // namespace

bool WolfLinkBattleRoot::init_(sead::Heap* heap) {
    (void)heap;
    auto* wolf = dynamicCast<WolfLinkActorTypeNode>(rawPtr(mActor), kActorVptrOffset);
    fieldAt<gptr<ksys::act::Actor>>(this, kWolfLinkActorOffset) = wolf;
    if (!wolf)
        return false;
    botw::abi::call<void>(kResetState, this);
    return true;
}

void WolfLinkBattleRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const bool ready = (botw::abi::call<bool>(kCheckTargetA, this) &&
                        botw::abi::call<bool>(kCheckTargetB, this)) ||
                       botw::abi::call<bool>(kCheckTargetC, this);
    if (!ready) {
        aiSetFailed(this);
        return;
    }

    auto* wolf = rawPtr(fieldAt<gptr<ksys::act::Actor>>(this, kWolfLinkActorOffset));
    fieldAt<be<bool>>(this, kWolfLinkFlag1Offset) = false;
    fieldAt<be<bool>>(this, kWolfLinkFlag0Offset) = false;
    fieldAt<be<f32>>(wolf, kWolfLinkCooldownOffset) = -1.0f;
    botw::abi::call<void>(kSetupBattle, this);
    if (botw::abi::call<bool>(kHasChild, this, 0u)) {
        botw::abi::call<void>(kStartInitialChild, this);
    } else {
        botw::abi::call<void>(kResetState, this);
        botw::abi::call<void>(kStartFallbackChild, this);
    }
}

void WolfLinkBattleRoot::leave_() {
    auto* wolf = rawPtr(fieldAt<gptr<ksys::act::Actor>>(this, kWolfLinkActorOffset));
    fieldAt<be<f32>>(wolf, kWolfLinkCooldownOffset) = 0.0f;
    wolf = rawPtr(fieldAt<gptr<ksys::act::Actor>>(this, kWolfLinkActorOffset));
    fieldAt<be<f32>>(wolf, kWolfLinkSlot6FloatOffset) = 0.0f;
}

void WolfLinkBattleRoot::loadParams_() {
    if (getStaticParam(&mAttackIntiationRange_s, "AttackIntiationRange")) {
        const f32 range = *mAttackIntiationRange_s;
        mAttackIntiationRangeSq = range * range;
    }
    getStaticParam(&mChanceToBarkOnAttackFail_s, "ChanceToBarkOnAttackFail");
    getStaticParam(&mUseChainAttack_s, "UseChainAttack");
    getDynamicParam(&mKeepTargetRange_d, "KeepTargetRange");
}

bool WolfLinkBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e330u, 0x1048e334u, 0x10174f88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10174f78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10174f68u>>(type);
}

BOTW_EXPORT(0x0298c794, &WolfLinkBattleRoot::init_);
BOTW_EXPORT(0x0298cc3c, &WolfLinkBattleRoot::enter_);
BOTW_EXPORT(0x0298e3e0, &WolfLinkBattleRoot::leave_);
BOTW_EXPORT(0x0298e41c, &WolfLinkBattleRoot::loadParams_);

BOTW_EXPORT(0x0298c640, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0298eb4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0298eb94, &WolfLinkBattleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
