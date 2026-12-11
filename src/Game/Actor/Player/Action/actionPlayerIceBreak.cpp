// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerIceBreak.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct IceBreakPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x8dc - 0x38c);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x1700 - 0x8e0);
    be<u32> mDamageParam{};
    be<u32> mEnterDamageParam{};
};
BOTW_CHECK_OFFSET(IceBreakPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(IceBreakPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(IceBreakPlayerView, mDamageParam, 0x1700);
BOTW_CHECK_OFFSET(IceBreakPlayerView, mEnterDamageParam, 0x1704);

} // namespace

void PlayerIceBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 was_frozen = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c);
    botw::abi::call<void>(0x02c64378u, this, params);
    if (was_frozen != 0) {
        auto* player = reinterpret_cast<IceBreakPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 4u;
    }
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) != 0) {
        if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            obj != nullptr) {
            auto* player = reinterpret_cast<IceBreakPlayerView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mEnterDamageParam));
        }
        auto* player = reinterpret_cast<IceBreakPlayerView*>(detail::ptrOf(mActor));
        void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
        detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);
    }
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d1a88u), 1u,
                          -1.0f);
}

void PlayerIceBreak::leave_() {
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) == 0)
        return;
    botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); obj != nullptr) {
        auto* player = reinterpret_cast<IceBreakPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam));
    }
    auto* player = reinterpret_cast<IceBreakPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);
}

bool PlayerIceBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff64u, 0x10491004u, 0x101d1a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d1a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d1a54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d1a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d1a34u>>(type);
}

void PlayerIceBreak::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
}

bool PlayerIceBreak::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca0828, &PlayerIceBreak::enter_);
BOTW_EXPORT(0x02ca0924, &PlayerIceBreak::calc_);
BOTW_EXPORT(0x02ca097c, &PlayerIceBreak::leave_);
BOTW_EXPORT(0x02ca0e74, &PlayerIceBreak::isChangeable);
BOTW_EXPORT(0x02ca0ce0, &PlayerIceBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca0e20, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca07c4, &constructActionWithPad<PlayerIceBreak, 0x101d1aa8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
