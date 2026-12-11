// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutReverse.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PlayerCutReverseActorView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0xdb4);
    be<u32> mAnimState1694{};
    BOTW_PAD(0x1698, 0x44c);
    be<f32> mTimer1ae4{};
    be<f32> mTimer1ae8{};
};
BOTW_CHECK_OFFSET(PlayerCutReverseActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerCutReverseActorView, mAnimState1694, 0x1694);
BOTW_CHECK_OFFSET(PlayerCutReverseActorView, mTimer1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerCutReverseActorView, mTimer1ae8, 0x1ae8);

} // namespace

void PlayerCutReverse::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<PlayerCutReverseActorView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x01000000u;
    auto* player2 = reinterpret_cast<PlayerCutReverseActorView*>(detail::ptrOf(mActor));
    player2->mTimer1ae4 = 0.0f;
    player2->mTimer1ae8 = 0.0f;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cb0c0u), -1.0f,
                          1u);
    botw::GuestLocal<be<u32>> animState;
    auto* actor3 = detail::ptrOf(mActor);
    auto* animField = &reinterpret_cast<PlayerCutReverseActorView*>(actor3)->mAnimState1694;
    botw::abi::call<void>(0x02d5a5d8u, actor3, animState.ptr());
    *animField = *animState;
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    auto* rumbleMgr =
        detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x10463fe8u)));
    botw::GuestLocal<be<s32>> rumblePattern;
    *rumblePattern = 1;
    botw::abi::call<void>(0x02daa580u, rumbleMgr, rumblePattern.ptr(), 1u);
}

bool PlayerCutReverse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fea4u, 0x10490f20u, 0x101cb0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb068u>>(type);
}

void PlayerCutReverse::calc_() {
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerCutReverse::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c73bc8, &PlayerCutReverse::enter_);
BOTW_EXPORT(0x02c73c74, &PlayerCutReverse::calc_);
BOTW_EXPORT(0x02c7411c, &PlayerCutReverse::isChangeable);
BOTW_EXPORT(0x02c73f88, &PlayerCutReverse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c740c8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c73b64, &constructActionWithPad<PlayerCutReverse, 0x101cb0dcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
