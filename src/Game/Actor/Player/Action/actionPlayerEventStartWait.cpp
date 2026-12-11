// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerEventStartWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct EventStartWaitPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x1700 - 0x38c);
    be<u32> mDamageParam{};
};
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mDamageParam, 0x1700);

struct EventStartWaitSubView {
    BOTW_PAD(0x00, 0x278);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(EventStartWaitSubView, mFlags, 0x278);

struct EventStartWaitEnvMgrView {
    BOTW_PAD(0x00, 0x175d0);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(EventStartWaitEnvMgrView, mFlags, 0x175d0);

} // namespace

void PlayerEventStartWait::leave_() {
    auto* player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(player, 0xe8, 0x63c) != 0) {
        auto* env = detail::readGlobalPtr<EventStartWaitEnvMgrView>(0x1046d3acu);
        auto* sub = botw::abi::call<EventStartWaitSubView*>(0x031cb9ecu, env);
        if (!sub || (static_cast<u32>(sub->mFlags) & 1u) == 0) {
            if (void* obj = botw::abi::call<void*>(0x037966a8u, player); obj != nullptr) {
                botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam));
            }
            void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
            detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);
        }
    }
    auto* env = detail::readGlobalPtr<EventStartWaitEnvMgrView>(0x1046d3acu);
    env->mFlags = static_cast<u32>(env->mFlags) & ~1u;
}

bool PlayerEventStartWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff00u, 0x10490fa0u, 0x101ce6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ce6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ce6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ce69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ce68cu>>(type);
}

bool PlayerEventStartWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c8bf70, &PlayerEventStartWait::leave_);
BOTW_EXPORT(0x02c8cc20, &PlayerEventStartWait::isChangeable);
BOTW_EXPORT(0x02c8ca8c, &PlayerEventStartWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8cbcc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
