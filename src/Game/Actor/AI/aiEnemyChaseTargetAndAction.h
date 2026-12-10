// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyChaseTargetAndAction : public ksys::act::ai::Ai {
  public:
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<const be<f32>> mLostDist_s{};
    gptr<const be<f32>> mLostSpeed_s{};
    gptr<const be<f32>> mLostAng_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyChaseTargetAndAction, mRepathTime_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyChaseTargetAndAction, mLostDist_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyChaseTargetAndAction, mLostSpeed_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyChaseTargetAndAction, mLostAng_s, 0x48);
        BOTW_CHECK_OFFSET(EnemyChaseTargetAndAction, mTargetActor_d, 0x4c);
    }
};
BOTW_CHECK_SIZE(EnemyChaseTargetAndAction, 0x50);

} // namespace uking::ai
