// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBackJumpLand.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct BackJumpTagPair {
    be<u32> mFirst{};
    be<u32> mSecond{};
};
BOTW_CHECK_SIZE(BackJumpTagPair, 0x08);

struct PlayerBackJumpActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsCtrl{};
    BOTW_PAD(0x398, 0x4a4);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0xbd);
    be<u8> mFlag901{};
    BOTW_PAD(0x902, 0x4ca);
    u8 mSubDcc[0x04]{};
    BOTW_PAD(0xdd0, 0x4c8);
    gptr<void> mEquipMgr{};
    BOTW_PAD(0x129c, 0x0c);
    be<u8> mFlag12a8{};
    BOTW_PAD(0x12a9, 0x433);
    be<s32> mField16dc{};
};
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mAsCtrl, 0x394);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mSubDcc, 0xdcc);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mEquipMgr, 0x1298);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(PlayerBackJumpActorView, mField16dc, 0x16dc);

} // namespace

void PlayerBackJumpLand::calc_() {
    auto* p1 = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(p1->mFlags83c) & 0x200u) != 0) {
        p1->mField16dc = 78;
        auto* mgr =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046ce48u)));
        auto* p1b = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0317295cu, mgr, p1b->mSubDcc);
    }
    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));
    auto* p2 = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(p2->mFlags840) & 0x100u) != 0 && static_cast<u8>(p2->mFlag901) == 0) {
        botw::abi::call<void>(0x02d9cfecu, p2);
    }
    botw::abi::call<void>(0x02d97270u, detail::ptrOf(mActor), 0u);
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
        if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0) {
            botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
        }
    }
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    auto* p3 = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(p3->mEquipMgr), 2u) != 0) {
        reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor))->mFlag12a8 = 1;
    }
    auto* p4 = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(p4->mAsCtrl), 0u, 0u) != 0) {
        botw::abi::call<void>(0x030ea2ccu, this);
        return;
    }
    botw::GuestLocal<BackJumpTagPair> tag;
    tag->mFirst = 0x0000ffffu;
    tag->mSecond = 0x037166a4u;
    auto* p5 = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(p5->mAsCtrl), 2u, 0u, 0u, 0u, tag.ptr(),
                             1u) != 0) {
        auto* p6 = reinterpret_cast<PlayerBackJumpActorView*>(detail::ptrOf(mActor));
        if ((static_cast<u32>(p6->mFlags83c) & 0x200u) != 0 ||
            (static_cast<u32>(p6->mFlags83c) & 0x100u) != 0) {
            botw::abi::call<void>(0x030ea2e0u, this);
            return;
        }
        mIsChangeable = 1;
    }
    botw::abi::call<void>(0x02d991f8u, detail::ptrOf(mActor));
}

bool PlayerBackJumpLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe58u, 0x10490eccu, 0x101c8ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c8a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8a78u>>(type);
}

void PlayerBackJumpLand::leave_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a4, -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x179c, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a0, 0.0f);
}

bool PlayerBackJumpLand::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c63cd0, &PlayerBackJumpLand::calc_);
BOTW_EXPORT(0x02c63e84, &PlayerBackJumpLand::leave_);
BOTW_EXPORT(0x02c64304, &PlayerBackJumpLand::isChangeable);
BOTW_EXPORT(0x02c64170, &PlayerBackJumpLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c642b0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c63a1c,
            &constructActionWithPad<PlayerBackJumpLand, 0x101c8af4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
