// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerSwim.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {
struct PlayerSwimSubView {
    be<u16> mFlags;
    BOTW_PAD(0x02, 0x0a);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(PlayerSwimSubView, mVtable, 0x0c);

struct PlayerSwimActorView {
    BOTW_PAD(0x0000, 0x083c);
    be<u32> mStateFlags;
    BOTW_PAD(0x0840, 0x15bc - 0x0840);
    u8 mRotationCtrl[0x04];
    BOTW_PAD(0x15c0, 0x1ac4 - 0x15c0);
    be<f32> mSwimDepth;
    BOTW_PAD(0x1ac8, 0x1e7c - 0x1ac8);
    PlayerSwimSubView mSubCtrl;
};
BOTW_CHECK_OFFSET(PlayerSwimActorView, mStateFlags, 0x083c);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mRotationCtrl, 0x15bc);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mSwimDepth, 0x1ac4);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mSubCtrl, 0x1e7c);

struct SwimRigidBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(SwimRigidBodyView, mFlags, 0xe8);

struct RawVec3 {
    be<u32> x;
    be<f32> y;
    be<u32> z;
};
BOTW_CHECK_SIZE(RawVec3, 0x0c);
} // namespace

bool PlayerSwim::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490234u, 0x1049127cu, 0x101e1e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e1e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e1e08u>>(type);
}

bool PlayerSwim::init_(sead::Heap* heap) { return true; }

void PlayerSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* player = reinterpret_cast<PlayerSwimActorView*>(detail::ptrOf(mActor));
    player->mStateFlags = static_cast<u32>(player->mStateFlags) & ~0x2u;

    botw::abi::call<void>(0x02d85874u, player);
    botw::abi::call<void>(0x02d97c40u, player, 0u, 0u);

    if ((static_cast<u32>(player->mStateFlags) & 0x8u) != 0u)
        botw::abi::call<void>(0x02d976ecu, player);

    if ((static_cast<u16>(player->mSubCtrl.mFlags) & 0x4u) != 0u)
        detail::vcallAt<void>(&player->mSubCtrl, 0x0c, 0x6c, 2u);

    auto* rigid_body = botw::abi::call<SwimRigidBodyView*>(0x037966a8u, player);
    if (rigid_body != nullptr) {
        botw::GuestLocal<sead::Vector3f> offset;
        offset->x = 0.0f;
        offset->y = 1.4f;
        offset->z = 0.0f;
        botw::abi::call<void>(0x0344ec48u, rigid_body, &*offset);
    }

    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    botw::GuestLocal<be<u32>> yaw_bits;
    botw::abi::call<void>(0x02d5a5d8u, player, &*yaw_bits);
    botw::abi::call<void>(0x02650b90u, player->mRotationCtrl, 0u, static_cast<u32>(*yaw_bits), 0u);

    if (rigid_body != nullptr) {
        botw::GuestLocal<RawVec3> vel_in;
        botw::abi::call<void>(0x0344a890u, rigid_body, &*vel_in);

        botw::GuestLocal<RawVec3> vel_out;
        vel_out->x = vel_in->x;
        const f32 damped_y = static_cast<f32>(vel_in->y) * 0.5f;
        vel_out->y = (damped_y < -15.0f) ? -15.0f : damped_y;
        vel_out->z = vel_in->z;

        botw::abi::call<void>(0x0344ae90u, rigid_body, &*vel_out);
        botw::abi::call<void>(0x03448a5cu, rigid_body, 0u);
        rigid_body->mFlags = static_cast<u32>(rigid_body->mFlags) | 0x00022000u;
    }

    botw::abi::call<void>(0x02d75480u, player);
    const void* child_name = (static_cast<f32>(player->mSwimDepth) > 0.05f)
                                 ? detail::globalPtr(0x101e20a4u)
                                 : detail::globalPtr(0x101e20b4u);
    botw::abi::call<void>(0x02d2c6a0u, this, child_name, 0u);
    mSwimStateFlag = 0u;
}

void PlayerSwim::loadParams_() {
    getStaticParam(&mCatchHeightL_s, "CatchHeightL");
    getStaticParam(&mCatchHeightH_s, "CatchHeightH");
    getStaticParam(&mEnableHeight_s, "EnableHeight");
}

BOTW_EXPORT(0x02d2f7d8, &PlayerSwim::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d2f894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d2f8e8, &PlayerSwim::init_);
BOTW_EXPORT(0x02d2c6a4, &PlayerSwim::enter_);
BOTW_EXPORT(0x02d2ecb0, &PlayerSwim::loadParams_);

} // namespace uking::ai
