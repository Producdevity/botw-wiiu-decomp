// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoApplyDamageForPlayer.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

struct PlayerMgrView {
    BOTW_PAD(0x00, 0x30);
    gptr<void> mPlayer{};
};
BOTW_CHECK_OFFSET(PlayerMgrView, mPlayer, 0x30);

} // namespace

bool DemoApplyDamageForPlayer::oneShot_() {
    if (botw::abi::call<s32>(0x021531a0u, this) == 0)
        return false;

    auto* mgr = rawPtr(botw::global_at<gptr<PlayerMgrView>, 0x10463f38u>());
    if (!mgr)
        return false;

    void* player = rawPtr(mgr->mPlayer);
    if (!player)
        return false;

    const auto* min_hp_ptr = detail::vcallAt<const be<s32>*>(rawPtr(mActor), 0xe8, 0x2bc);
    const s32 min_hp = min_hp_ptr ? static_cast<s32>(*min_hp_ptr) : 1;

    const s32 cur_hp = botw::abi::call<s32>(0x02d49994u, mgr);
    if (cur_hp < min_hp) {
        const s32 cur_hp2 = botw::abi::call<s32>(0x02d49994u, mgr);
        detail::vcallAt<void>(player, 0xe8, 0xa24, min_hp - cur_hp2);
    } else {
        detail::vcallAt<void>(player, 0xe8, 0xa24, 0);
    }
    return true;
}

bool DemoApplyDamageForPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487df0u, 0x10487df4u, 0x1002f6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487de8u, 0x10487decu, 0x1002f6ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f6ccu>>(type);
}

bool DemoApplyDamageForPlayer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02153240u, this, heap);
}
void DemoApplyDamageForPlayer::loadParams_() { botw::abi::tail_call<void>(0x02153248u, this); }

BOTW_EXPORT(0x021537dc, &DemoApplyDamageForPlayer::oneShot_);
BOTW_EXPORT(0x021538d8, &DemoApplyDamageForPlayer::init_);
BOTW_EXPORT(0x021538dc, &DemoApplyDamageForPlayer::loadParams_);
BOTW_EXPORT(0x02153788, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215314cu>);
BOTW_EXPORT(0x02153bac, &DemoApplyDamageForPlayer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02153724,
            &constructActionWithPad<DemoApplyDamageForPlayer, 0x1002f720u, 0x021530e0u, 0x4u>);

} // namespace uking::action
