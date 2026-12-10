// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyRigidBodySpinDie : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRiseSpeed_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<bool>> mIsFinishedByBgHit_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRigidBodySpinDie, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(EnemyRigidBodySpinDie, mRiseSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(EnemyRigidBodySpinDie, mRotSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(EnemyRigidBodySpinDie, mIsFinishedByBgHit_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRigidBodySpinDie, mASName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyRigidBodySpinDie, 0x2c);

} // namespace uking::action
