// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonMove.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/dungeonMoveHelpers.h"

namespace uking::action {

namespace {

void releaseDungeonEffectHandle(void* slot) {
    void* handle = detail::readPtr(slot, 0x00);
    if (handle != nullptr &&
        detail::readField<u32>(handle, 0x0c) == detail::readField<u32>(slot, 0x04)) {
        handle = detail::readPtr(slot, 0x00);
        if (handle != nullptr &&
            detail::readField<u32>(handle, 0x0c) == detail::readField<u32>(slot, 0x04)) {
            void* owner = detail::readPtr(handle, 0x10);
            const u32 tag = detail::readField<u32>(detail::readPtr(handle, 0x14), 0x00);
            botw::abi::call<void>(0x03b9f470u, owner, detail::globalPtr(0x10035854u), tag);
            void* handle2 = detail::readPtr(slot, 0x00);
            const u32 tag2 = detail::readField<u32>(detail::readPtr(handle2, 0x14), 0x00);
            botw::abi::call<void>(0x03ba12a8u, owner, handle2, detail::globalPtr(0x10035854u),
                                  tag2);
            botw::abi::call<void>(0x03b95ad8u, detail::readPtr(slot, 0x00), 0xffffffffu);
        }
    }
}

} // namespace

void DungeonMove::loadParams_() {
    getStaticParam(&mAccel_s, "Accel");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

bool DungeonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ee4u, 0x10486ee8u, 0x10035844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10035834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10035824u>>(type);
}

void DungeonMove::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kSoundMgr = 0x1047c390u;
    constexpr u32 kGetSoundIdx = 0x021727a0u;
    constexpr u32 kGetSound = 0x03596a28u;
    constexpr s32 kSounds = 0x50;
    constexpr s32 kIsPlaying = 0x5a4;
    (void)params;
    auto* dungeon = getDungeonTransform();
    mSpeed = *detail::ptrOf(mMoveSpeed_m);
    DungeonHome home(detail::ptrOf(mActor));
    if (dungeon != nullptr)
        mCurrentPos = home.getMovedPosition(dungeon, mPart, mPartId);
    mField58 = 0;
    mTargetPos = home.getPosition(*detail::ptrOf(mDynMoveDis_d));
    mMovedDistance = 0.0f;
    mFlags.set(Flag_Changeable);
    const u32 sound_idx = botw::abi::call<u32>(kGetSoundIdx, this);
    auto* sound = botw::abi::call<void*>(
        kGetSound, detail::readPtr(detail::readGlobalPtr(kSoundMgr), kSounds), sound_idx);
    if (sound != nullptr)
        detail::writeField<u8>(sound, kIsPlaying, 1);
}

void DungeonMove::calc_() {
    constexpr u32 kSoundMgr = 0x1047c390u;
    constexpr u32 kGetSoundIdx = 0x021727a0u;
    constexpr u32 kGetSound = 0x03596a28u;
    constexpr u32 kGetCoreId = 0x020077c4u;
    constexpr u32 kChase = 0x02034490u;
    constexpr u32 kChaseVec = 0x020077e4u;

    auto* actor = detail::ptrOf(mActor);
    const f32 accel = static_cast<f32>(*detail::ptrOf(mAccel_s));
    const f32 delta1 = actor::getDeltaTime(botw::abi::call<u32>(kGetCoreId));
    botw::abi::call<void>(kChase, &mMovedDistance, static_cast<f32>(mSpeed), accel * delta1);

    const f32 speed = static_cast<f32>(mMovedDistance);
    const f32 delta2 = actor::getDeltaTime(botw::abi::call<u32>(kGetCoreId));
    const u8 reached = static_cast<u8>(
        botw::abi::call<u32>(kChaseVec, &mCurrentPos, &mTargetPos, speed * delta2) & 0xffu);

    bool moved = false;
    const u32 sound_idx = botw::abi::call<u32>(kGetSoundIdx, this);
    auto* sound = botw::abi::call<void*>(
        kGetSound, detail::readPtr(detail::readGlobalPtr(kSoundMgr), 0x50), sound_idx);

    if (detail::readPtr(this, 0x50) != nullptr && mField58 == 0u) {
        const f32 home_x = detail::readField<f32>(actor, 0x238);
        const f32 home_y = detail::readField<f32>(actor, 0x248);
        const f32 home_z = detail::readField<f32>(actor, 0x258);

        botw::GuestLocal<actor::Mtx34> work_mtx;
        botw::GuestLocal<actor::Mtx34> trans_mtx;
        botw::abi::call<void>(0x020225b4u, work_mtx.ptr(), detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x03c7006cu, trans_mtx.ptr(), -home_x, -home_y, -home_z);
        botw::abi::call<void>(0x03c6fe90u, work_mtx.ptr(), trans_mtx.ptr(), work_mtx.ptr());
        botw::abi::call<void>(0x03c7006cu, trans_mtx.ptr(), static_cast<f32>(mCurrentPos.x),
                              static_cast<f32>(mCurrentPos.y), static_cast<f32>(mCurrentPos.z));
        botw::abi::call<void>(0x03c6fe90u, trans_mtx.ptr(), work_mtx.ptr(), work_mtx.ptr());

        if (void* dungeon = getDungeonTransform()) {
            botw::abi::call<void>(0x034d3de8u, dungeon, &mPart, work_mtx.ptr(),
                                  static_cast<u32>(mPartId));
        }
        if (void* sub_mgr = detail::readPtr(detail::readGlobalPtr(0x1046fe50u), 0x24)) {
            const s32 sub_idx = detail::readField<s32>(this, 0x54);
            if (sub_idx >= 0) {
                botw::abi::call<void>(0x0348352cu, sub_mgr, sub_idx, work_mtx.ptr());
            }
        }
        moved = true;
        if (sound != nullptr) {
            detail::writeField<u32>(sound, 0x548, detail::readField<u32>(work_mtx.ptr(), 0x2c));
            detail::writeField<u32>(sound, 0x540, detail::readField<u32>(work_mtx.ptr(), 0x0c));
            detail::writeField<u32>(sound, 0x544, detail::readField<u32>(work_mtx.ptr(), 0x1c));
        }
        if (mField58 == 0u && reached != 0u) {
            releaseDungeonEffectHandle(detail::ptrOf(mSoundHandle));
            botw::abi::call<void>(0x02953b3cu, actor,
                                  static_cast<s32>(*detail::ptrOf(mCameraPattern_m)), 0u, sound_idx,
                                  static_cast<f32>(*detail::ptrOf(mCameraPower_m)),
                                  static_cast<f32>(*detail::ptrOf(mCameraRange_m)));
            setFinished();
        }
    }

    mField58 = reached;
    if (moved) {
        void* slot = detail::ptrOf(mSoundHandle);
        void* handle = detail::readPtr(slot, 0x00);
        if (handle == nullptr ||
            detail::readField<u32>(handle, 0x0c) != detail::readField<u32>(slot, 0x04)) {
            botw::abi::call<void>(0x02172b70u, this);
        }
    } else {
        releaseDungeonEffectHandle(detail::ptrOf(mSoundHandle));
    }

    if (sound != nullptr)
        botw::abi::call<void>(0x0359638cu, sound);
}

BOTW_EXPORT(0x02173138, &DungeonMove::loadParams_);
BOTW_EXPORT(0x0217364c, &DungeonMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021729f0, &DungeonMove::enter_);
BOTW_EXPORT(0x02172c6c, &DungeonMove::calc_);

} // namespace uking::action
