// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossBowChildDeviceRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  private:
    bool isParentDead_() const;
    void propagateTargetAndAngle_(f32 step_angle);
    void changeToSpawn_();
    void changeToGale_(f32 step_angle);
    void changeToSky_(f32 step_angle);
    void changeToReflect_(f32 step_angle);
    void updateLifetime_();

  protected:
    gptr<const be<f32>> mXRotateSpeed_s{};
    gptr<const be<f32>> mSlowRate_s{};
    gptr<const be<s32>> mCount_m{};
    be<s32> mBulletId{-1};
    be<u8> mIsReflectAmongChild{};
    be<u8> mIsIgnoreHeightOffset{};
    be<u8> mFlag32{};
    BOTW_PAD(0x33, 0x0d);
    be<s32> mRequestState{7};
    be<s32> mPendingState{7};
    u8 mParentActor[0x0c]{};
    u8 mTargetActor[0x0c]{};
    be<f32> mLifeTimer{};
    be<f32> mMaxLife{};
    be<f32> mTimer68{-1.0f};
    be<f32> mXRotateSpeed{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mXRotateSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mSlowRate_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mCount_m, 0x28);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mBulletId, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mIsReflectAmongChild, 0x30);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mIsIgnoreHeightOffset, 0x31);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mFlag32, 0x32);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mRequestState, 0x40);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mPendingState, 0x44);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mParentActor, 0x48);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mTargetActor, 0x54);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mLifeTimer, 0x60);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mMaxLife, 0x64);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mTimer68, 0x68);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mXRotateSpeed, 0x6c);
    }
};
BOTW_CHECK_SIZE(SiteBossBowChildDeviceRoot, 0x70);

} // namespace uking::ai
