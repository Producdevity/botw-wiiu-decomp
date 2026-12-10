// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyRigidBodyDie : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRiseSpeed_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRigidBodyDie, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(EnemyRigidBodyDie, mRiseSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(EnemyRigidBodyDie, mASName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(EnemyRigidBodyDie, 0x24);

} // namespace uking::action
