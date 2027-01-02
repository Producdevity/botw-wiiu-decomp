// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <limits>

#include "Game/Actor/actorHelpers.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormBlownOff : public ksys::act::ai::Action {
  public:
    static SandwormBlownOff* construct(SandwormBlownOff* self, const InitArg* arg);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    /// gsys::BoneAccessKeyEx
    struct BoneKeyEx {
        actor::BoneKey mKey;
        BOTW_PAD(0x04, 0x1c);
    };
    BOTW_CHECK_SIZE(BoneKeyEx, 0x20);

    /// Counts down from the initial value.
    struct Timer {
        be<f32> mValue;
        be<f32> mInitialValue;
        be<f32> mRate;

        bool isRunning() const { return mValue > std::numeric_limits<f32>::epsilon(); }
        void update() { botw::abi::call<void>(0x037924b4u, this); }
    };
    BOTW_CHECK_SIZE(Timer, 0x0c);

    bool updateIsMoving(void* controller);
    bool isPathClear(void* controller);
    bool blowOff(void* controller);
    s32 getDamage() const;
    bool isDamageRigidHit(const void* damage_mgr) const;
    void playAS(const sead::SafeString& name);

    gptr<const be<s32>> mLimitDamage_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mTimer_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mDamageASName_s{};
    sead::SafeString mSmallDamageASName_s{};
    sead::SafeString mDamageRigidName_s{};
    BoneKeyEx mFirstBone{};
    BoneKeyEx mSecondBone{};
    /// Time for which the actor keeps moving after its path was clear.
    be<f32> mMoveTime{};
    Timer mTimer{};
    be<s32> mInitialLife{};
    u8 mIsJustEntered{};
    BOTW_PAD(0x95, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormBlownOff, mLimitDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mSandOffsetSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mTargetSandOffset_s, 0x18);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mTimer_s, 0x1c);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mDamageASName_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mSmallDamageASName_s, 0x30);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mDamageRigidName_s, 0x38);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mFirstBone, 0x40);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mSecondBone, 0x60);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mMoveTime, 0x80);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mTimer, 0x84);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mInitialLife, 0x90);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mIsJustEntered, 0x94);
    }
};
BOTW_CHECK_SIZE(SandwormBlownOff, 0x98);

} // namespace uking::action
