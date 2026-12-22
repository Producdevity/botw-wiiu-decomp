// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRestorePlayerPosAndRotate.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct PlayerRefView {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(PlayerRefView, 0x0c);

struct Matrix34Buf {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Matrix34Buf, 0x30);

} // namespace

RestorePlayerPosAndRotate* RestorePlayerPosAndRotate::construct(RestorePlayerPosAndRotate* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<RestorePlayerPosAndRotate*>(detail::allocObject(0x5cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10095e64u);
    for (s32 off = 0x10; off <= 0x18; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    for (u32 i = 0; i < 12; ++i) {
        detail::writeField<u32>(self, 0x20 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549e00u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549e04u));
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549e08u));
    return self;
}

bool RestorePlayerPosAndRotate::oneShot_() {
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(this, 0x50, detail::readField<u32>(actor, 0x274));
    detail::writeField<u32>(this, 0x54, detail::readField<u32>(actor, 0x278));
    detail::writeField<u32>(this, 0x58, detail::readField<u32>(actor, 0x27c));

    botw::GuestLocal<sead::Vector3f> pos{};
    pos->x = detail::readGlobal<f32>(0x10549dd0u);
    pos->y = detail::readGlobal<f32>(0x10549dd4u);
    pos->z = detail::readGlobal<f32>(0x10549dd8u);

    void* gd_mgr_pos = detail::readGlobalPtr(0x1046d5b0u);
    if (botw::abi::call<s32>(0x0320fcd0u, detail::readPtr(detail::readPtr(gd_mgr_pos, 0x710), 0x0),
                             pos.ptr(), &mGameDataVec3fPlayerPos_d,
                             static_cast<u32>(detail::readField<u8>(gd_mgr_pos, 0x714)), 1u) == 0) {
        return false;
    }

    botw::GuestLocal<be<f32>> dir_y{};
    *dir_y = detail::readGlobal<f32>(0x10095de8u);
    void* gd_mgr_rot = detail::readGlobalPtr(0x1046d5b0u);
    if (botw::abi::call<s32>(0x0320fb40u, detail::readPtr(detail::readPtr(gd_mgr_rot, 0x710), 0x0),
                             dir_y.ptr(), &mGameDataFloatPlayerDirectionY_d,
                             static_cast<u32>(detail::readField<u8>(gd_mgr_rot, 0x714)), 1u) == 0) {
        return false;
    }

    botw::GuestLocal<sead::Vector3f> rot_vec{};
    rot_vec->x = detail::readGlobal<f32>(0x10549dd0u);
    rot_vec->y = static_cast<f32>(*dir_y);
    rot_vec->z = detail::readGlobal<f32>(0x10549dd8u);

    void* target_mtx = detail::fieldPtr(this, 0x20);
    botw::abi::call<void>(0x03c700fcu, target_mtx, detail::readField<f32>(this, 0x50),
                          detail::readField<f32>(this, 0x54), detail::readField<f32>(this, 0x58));

    botw::GuestLocal<Matrix34Buf> pos_mtx{};
    botw::abi::call<void>(0x03c7006cu, pos_mtx.ptr(), static_cast<f32>(pos->x),
                          static_cast<f32>(pos->y), static_cast<f32>(pos->z));

    botw::GuestLocal<Matrix34Buf> rot_mtx{};
    botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot_vec.ptr());
    botw::abi::call<void>(0x03c6fe90u, rot_mtx.ptr(), target_mtx, target_mtx);
    botw::abi::call<void>(0x03c6fe90u, pos_mtx.ptr(), target_mtx, target_mtx);

    botw::GuestLocal<PlayerRefView> player_ref{};
    player_ref->mFlag0 = 0;
    player_ref->mPtr4 = nullptr;
    player_ref->mFlag8 = 0;
    botw::abi::call<void>(0x02d41c94u, player_ref.ptr());
    if (!detail::ptrOf(player_ref->mPtr4)) {
        botw::abi::call<void>(0x031f9d70u, player_ref.ptr(), 2u);
        return false;
    }

    botw::abi::call<void>(0x02d38e98u, player_ref.ptr(), target_mtx);
    botw::abi::call<void>(0x031f9d70u, player_ref.ptr(), 2u);
    return true;
}

void RestorePlayerPosAndRotate::loadParams_() {
    getDynamicParam(&mGameDataVec3fPlayerPos_d, "GameDataVec3fPlayerPos");
    getDynamicParam(&mGameDataFloatPlayerDirectionY_d, "GameDataFloatPlayerDirectionY");
}

bool RestorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a338u, 0x1048a33cu, 0x10095e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095decu>>(type);
}

BOTW_EXPORT(0x02389068, &RestorePlayerPosAndRotate::construct);
BOTW_EXPORT(0x0238917c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023891d0, &RestorePlayerPosAndRotate::oneShot_);
BOTW_EXPORT(0x023893b0, &RestorePlayerPosAndRotate::loadParams_);
BOTW_EXPORT(0x02389ad0, &RestorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
