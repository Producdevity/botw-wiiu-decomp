// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPullSword.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct PlayerPullSwordActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModelBind{};
    BOTW_PAD(0x398, 0x4a8);
    be<u32> mFlags840{};
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x8e0 - 0x848);
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x1298 - 0x8e8);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x12a8 - 0x129c);
    be<u8> mCanPull{};
    BOTW_PAD(0x12a9, 0x12fc - 0x12a9);
    sead::Vector3f mVec12fc{};
    sead::Vector3f mVec1308{};
    BOTW_PAD(0x1314, 0x16dc - 0x1314);
    be<u32> mField16dc{};
    BOTW_PAD(0x16e0, 0x1a24 - 0x16e0);
    be<u32> mPullTimer{};
    BOTW_PAD(0x1a28, 0x1ae4 - 0x1a28);
    be<f32> mSpeed1{};
    be<f32> mSpeed2{};
};
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mModelBind, 0x394);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mCanPull, 0x12a8);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mVec12fc, 0x12fc);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mVec1308, 0x1308);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mField16dc, 0x16dc);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mPullTimer, 0x1a24);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mSpeed1, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mSpeed2, 0x1ae8);

struct PullSwordCameraSubView {
    BOTW_PAD(0x00, 0x3c);
    be<u8> mEnabled{};
};
BOTW_CHECK_OFFSET(PullSwordCameraSubView, mEnabled, 0x3c);

struct PullSwordEnvMgrView {
    BOTW_PAD(0x00, 0x175d0);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(PullSwordEnvMgrView, mFlags, 0x175d0);

} // namespace

void PlayerPullSword::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<PlayerPullSwordActorView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x80u;
    player->mSpeed1 = 0.0f;
    player->mSpeed2 = 0.0f;
    botw::abi::call<void>(0x02d6b514u, player);
    mPullState = 0;
    player->mVec12fc.x = 0.0f;
    player->mVec12fc.y = 0.0f;
    player->mVec12fc.z = -1.0f;
    player->mVec1308.x = 0.0f;
    player->mVec1308.y = 0.0f;
    player->mVec1308.z = 1.0f;
    auto* life_ptr = detail::vcallAt<const be<s32>*>(player, 0xe8, 0x2bc);
    const s32 max_life = life_ptr ? static_cast<s32>(*life_ptr) : 1;
    const s32 cur_life = detail::vcallAt<s32>(player, 0xe8, 0xa0c);
    player->mCanPull = ((max_life - cur_life) >= static_cast<s32>(*mSuccessLife_s)) ? 1 : 0;
    botw::abi::call<void>(0x02d49c94u, detail::readGlobalPtr(0x10463f38u));
    player->mPullTimer = 0;
    botw::GuestLocal<be<s32>> flag(1);
    botw::abi::call<void>(0x02de35dcu, detail::readGlobalPtr(0x104640d8u), flag.ptr(), 0x1u);
}

void PlayerPullSword::calc_() {
    auto* player = reinterpret_cast<PlayerPullSwordActorView*>(detail::ptrOf(mActor));
    const f32 blend_5bec = detail::readGlobal<f32>(0x101d5becu);
    const f32 thresh_5c10 = detail::readGlobal<f32>(0x101d5c10u);

    if (botw::abi::call<u32>(0x02d49a54u, detail::readGlobalPtr(0x10463f38u)) == 0u &&
        static_cast<s8>(mPullState) != 10) {
        mPullState = 10;
        player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x100u;
        player->mFlags844 = static_cast<u32>(player->mFlags844) | 1u;
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101d5c14u));
        botw::abi::call<void>(0x0370e148u, detail::ptrOf(player->mModelBind), key.ptr(),
                              blend_5bec);
        botw::abi::call<void>(0x0200848cu, player, 3u);
    }
    botw::abi::call<void>(0x03713120u, detail::ptrOf(player->mModelBind), 0x42u, 0x21u, 1u, 0u);

    const s8 state_before = static_cast<s8>(mPullState);
    if (state_before != 0 && state_before != 6 && state_before != 9 && state_before != 7 &&
        state_before != 8 && state_before != 10) {
        botw::abi::call<void>(0x02cbe5d0u, this);
        if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mSub1298), 0u) == 0u) {
            player->mFlags844 = static_cast<u32>(player->mFlags844) | 0x04000000u;
            mPullState = 7;
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101d5c24u));
            botw::abi::call<void>(0x0370e148u, detail::ptrOf(player->mModelBind), key.ptr(),
                                  blend_5bec);
            botw::abi::call<void>(0x0200848cu, player, 3u);
        }
    }

    if (static_cast<f32>(player->mVec12fc.x) > thresh_5c10) {
        botw::abi::call<void>(0x037924b4u, &player->mVec12fc.x);
    }

    if (static_cast<s8>(mPullState) == 0) {
        player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x10000000u;
        if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mSub1298), 0x0eu) != 0u) {
            player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x04000000u;
            mPullState = 8;
            player->mField16dc = 14u;
        }
    } else {
        player->mFlags840 = (static_cast<u32>(player->mFlags840) & ~0x10000000u) | 0x20000000u;
        const s8 cur_state = static_cast<s8>(mPullState);
        if (cur_state != 7 && cur_state != 6 && cur_state != 0) {
            player->mField16dc = 14u;
        }
    }

    auto advancePullStage = [&](s8 next_state, u32 key_addr) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mModelBind), 0u, 0u) != 0u) {
            botw::GuestLocal<be<s32>> arg(1);
            botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), arg.ptr(), 1u);
            mPullState = next_state;
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
            botw::abi::call<void>(0x0370e148u, detail::ptrOf(player->mModelBind), key.ptr(),
                                  blend_5bec);
        }
    };

    switch (static_cast<s8>(mPullState)) {
    case 0: {
        player->mField16dc = 14u;
        if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mSub1298), 0u) == 0u) {
            return;
        }
        botw::abi::call<void>(0x03073758u, 14u);
        if (botw::abi::call<u32>(0x02e18f24u, 0u) == 0u &&
            botw::abi::call<u32>(0x02d49a54u, detail::readGlobalPtr(0x10463f38u)) == 1u) {
            mPullState = 9;
            player->mFlags844 = static_cast<u32>(player->mFlags844) | 0x04000000u;
            const f32 blend_5be8 = detail::readGlobal<f32>(0x101d5be8u);
            botw::GuestLocal<detail::LocalStorage<8>> key0;
            detail::copyWords(key0.ptr(), detail::globalPtr(0x101d595cu), 2u);
            botw::abi::call<void>(0x0370e720u, detail::ptrOf(player->mModelBind), 0u, 0u,
                                  key0.ptr(), blend_5be8);
            botw::GuestLocal<detail::LocalStorage<8>> key1;
            detail::copyWords(key1.ptr(), detail::globalPtr(0x101d595cu), 2u);
            botw::abi::call<void>(0x0370e720u, detail::ptrOf(player->mModelBind), 1u, 0u,
                                  key1.ptr(), blend_5be8);
            const u32 c_5bf4 = detail::readGlobal<u32>(0x101d5bf4u);
            const u32 c_5bec = detail::readGlobal<u32>(0x101d5becu);
            detail::writeField<u32>(player, 0x1304, c_5bec);
            detail::writeField<u32>(player, 0x1300, c_5bf4);
            detail::writeField<u32>(player, 0x12fc, c_5bf4);
        } else {
            mPullState = 1;
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101d5c3cu));
            botw::abi::call<void>(0x0370e148u, detail::ptrOf(player->mModelBind), key.ptr(),
                                  blend_5bec);
            botw::abi::call<void>(0x02cbe74cu, this);
        }
        break;
    }
    case 1:
        advancePullStage(2, 0x101d5c54u);
        break;
    case 2:
        advancePullStage(3, 0x101d5c6cu);
        break;
    case 3:
        advancePullStage(4, 0x101d5c84u);
        break;
    case 4:
        advancePullStage(5, 0x101d5c9cu);
        break;
    case 5: {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mModelBind), 0u, 0u) != 0u) {
            botw::GuestLocal<be<s32>> arg(2);
            botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), arg.ptr(), 1u);
            mPullState = 6;
            setFinished();
        }
        break;
    }
    case 6:
        setFinished();
        break;
    case 7:
        if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mModelBind), 0u, 0u) != 0u) {
            setFailed();
        }
        break;
    case 8:
        setFailed();
        break;
    case 9:
        if (!(static_cast<f32>(player->mVec12fc.x) > thresh_5c10)) {
            setFailed();
        }
        break;
    case 10:
        player->mFlags844 = static_cast<u32>(player->mFlags844) | 0x04000000u;
        setFailed();
        break;
    default:
        break;
    }
}

void PlayerPullSword::leave_() {
    auto* player = reinterpret_cast<PlayerPullSwordActorView*>(detail::ptrOf(mActor));
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x10000000u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x20000000u;
    if (static_cast<s8>(mPullState) != 6) {
        botw::abi::call<void>(0x0200848cu, player, 3);
        auto* cam_sub = detail::vcallAt<PullSwordCameraSubView*>(player, 0xe8, 0x314);
        cam_sub->mEnabled = 1;
        botw::abi::call<void>(0x0370e02cu, detail::ptrOf(player->mModelBind));
    }
    auto* env = detail::readGlobalPtr<PullSwordEnvMgrView>(0x1046d3acu);
    if ((static_cast<u32>(env->mFlags) & 0x40u) == 0) {
        void* mgr = detail::readGlobalPtr(0x104640d8u);
        botw::GuestLocal<be<s32>> flag(1);
        botw::abi::call<void>(0x02de367cu, mgr, flag.ptr());
    }
}

void PlayerPullSword::loadParams_() {
    getStaticParam(&mLifeDecInterval1_s, "LifeDecInterval1");
    getStaticParam(&mLifeDecInterval2_s, "LifeDecInterval2");
    getStaticParam(&mLifeDecInterval3_s, "LifeDecInterval3");
    getStaticParam(&mLifeDecInterval4_s, "LifeDecInterval4");
    getStaticParam(&mLifeDecInterval5_s, "LifeDecInterval5");
    getStaticParam(&mInterruptInterval_s, "InterruptInterval");
    getStaticParam(&mSuccessLife_s, "SuccessLife");
}

bool PlayerPullSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffd0u, 0x10491070u, 0x101d59d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d59c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5974u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5964u>>(type);
}

bool PlayerPullSword::isChangeable() const { return false; }

BOTW_EXPORT(0x02cbe418, &PlayerPullSword::enter_);
BOTW_EXPORT(0x02cbe8bc, &PlayerPullSword::calc_);
BOTW_EXPORT(0x02cbf044, &PlayerPullSword::leave_);
BOTW_EXPORT(0x02cbf100, &PlayerPullSword::loadParams_);

BOTW_EXPORT(0x02cbfcb0, &PlayerPullSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbfdf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cbfe44, &PlayerPullSword::isChangeable);

} // namespace uking::action
