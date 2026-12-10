// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct AttackParamEntry {
    BOTW_PAD(0x00, 0x2c);
    be<s32> mPower{};
};
BOTW_CHECK_OFFSET(AttackParamEntry, mPower, 0x2c);

struct ActorSub78 {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount{};
    gptr<gptr<AttackParamEntry>> mEntries{};
};
BOTW_CHECK_OFFSET(ActorSub78, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(ActorSub78, mEntries, 0x244);

struct ActorSub39C {
    BOTW_PAD(0x00, 0x78);
    gptr<ActorSub78> mSub78{};
};
BOTW_CHECK_OFFSET(ActorSub39C, mSub78, 0x78);

struct ActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<ActorSub39C> mSub39C{};
};
BOTW_CHECK_OFFSET(ActorView, mSub39C, 0x39c);

} // namespace

bool WillBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b008u, 0x1048b00cu, 0x100bcbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b000u, 0x1048b004u, 0x100bcba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bcb98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bcb88u>>(type);
}

bool WillBallAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02466484u, this, heap);
}
void WillBallAttack::calc_() { botw::abi::tail_call<void>(0x02466798u, this); }

void WillBallAttack::loadParams_() {
    botw::abi::call<void>(0x02466d68u, this);
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsAbleGuard_s, "IsAbleGuard");
}

void WillBallAttack::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x0246648cu, this); // uking::action::WillBallBase::enter_
    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    auto* sub78 = detail::ptrOf(detail::ptrOf(actor->mSub39C)->mSub78);
    auto* entries = detail::ptrOf(sub78->mEntries);
    u32 idx = (static_cast<u32>(sub78->mEntryCount) > 8u) ? 8u : 0u;
    auto* entry = detail::ptrOf(entries[idx]);

    s32 power = static_cast<s32>(static_cast<f32>(static_cast<s32>(entry->mPower)));
    s32 reaction = static_cast<s32>(*mReactionLevel_s);
    if (reaction < 0) {
        reaction = static_cast<s32>(static_cast<u32>(power) - 1u) / 4;
        if (reaction < 0) {
            reaction = 0;
        } else if (reaction > 2) {
            reaction = 2;
        }
    }

    u32 able_guard = *reinterpret_cast<const u8*>(detail::ptrOf(mIsAbleGuard_s));
    botw::abi::call<void>(0x02951370u, actor, power, static_cast<u32>(reaction) & 0xffu, able_guard,
                          0, 1, 0);
}

void WillBallAttack::leave_() {
    botw::abi::call<void>(0x02466d4cu, this);
    botw::abi::call<void>(0x0295163cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x024654c8, &WillBallAttack::enter_);
BOTW_EXPORT(0x024655a4, &WillBallAttack::leave_);
BOTW_EXPORT(0x024655d8, &WillBallAttack::loadParams_);
BOTW_EXPORT(0x024654c4, &WillBallAttack::init_);
BOTW_EXPORT(0x024655a0, &WillBallAttack::calc_);
BOTW_EXPORT(0x02465470, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02466430u>);
BOTW_EXPORT(0x02465748, &WillBallAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02465400, &constructActionWithPad<WillBallAttack, 0x100bcbf4u, 0x0246634cu, 0x4cu>);

} // namespace uking::action
