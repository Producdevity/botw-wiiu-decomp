// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossCloneBulletRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossCloneBulletRoot* construct(PriestBossCloneBulletRoot* self,
                                                const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  private:
    void clearPendingTarget_();
    void updateLifeTimer_();
    void updateWaitingTarget_();
    void stepTowardTarget_();
    void updateReceivedTarget_();
    void lockMsg_();
    void unlockMsg_();
    void updateActivationState_();

  protected:
    BOTW_PAD(0x20, 0x04);
    gptr<gptr<void>> mMetaUnitPtr{};
    be<f32> mLifeTimer{};
    be<f32> mMaxLifeTimer{};
    be<f32> mField30{};
    u8 mTargetLink[0x0c]{};
    u8 mSubobject40[0x1c]{};
    be<u8> mHasPendingTarget{};
    BOTW_PAD(0x5d, 0x03);
    gptr<const void> mSubobjectVtbl{};
    be<s32> mPendingMode{};
    BOTW_PAD(0x68, 0x0c);
    u8 mPendingLink[0x0c]{};
    sead::Vector3f mPendingPos{};
    BOTW_PAD(0x8c, 0x08);
    u8 mMsgReceiver[0x10]{};
    be<u32> mMsgType{};
    u8 mMsgLink[0x0c]{};
    be<u8> mMsgFlag{};
    BOTW_PAD(0xb5, 0x03);
    be<u32> mMsgLock{};
    be<u8> mIsActive{};
    BOTW_PAD(0xbd, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMetaUnitPtr, 0x24);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mLifeTimer, 0x28);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMaxLifeTimer, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mField30, 0x30);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mTargetLink, 0x34);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mSubobject40, 0x40);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mHasPendingTarget, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mSubobjectVtbl, 0x60);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mPendingMode, 0x64);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mPendingLink, 0x74);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mPendingPos, 0x80);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMsgReceiver, 0x94);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMsgType, 0xa4);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMsgLink, 0xa8);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMsgFlag, 0xb4);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mMsgLock, 0xb8);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mIsActive, 0xbc);
    }
};
BOTW_CHECK_SIZE(PriestBossCloneBulletRoot, 0xc0);

} // namespace uking::ai
