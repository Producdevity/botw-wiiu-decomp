// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyFindShootable : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mGrabCheckRadius_s{};
    gptr<const be<bool>> mCanGrabHeavy_s{};
    gptr<const sead::Vector3f> mAttOffset_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<const be<f32>> mChaseItemDist_s{};
    gptr<const be<f32>> mChaseItemSpeed_s{};
    sead::Vector3f mTargetPos{};
    u8 mTargetFlag{};
    BOTW_PAD(0x45, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFindShootable, mGrabCheckRadius_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mCanGrabHeavy_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mAttOffset_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mTargetActor_d, 0x2c);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mChaseItemDist_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mChaseItemSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mTargetPos, 0x38);
        BOTW_CHECK_OFFSET(EnemyFindShootable, mTargetFlag, 0x44);
    }
};
BOTW_CHECK_SIZE(EnemyFindShootable, 0x48);

} // namespace uking::ai
