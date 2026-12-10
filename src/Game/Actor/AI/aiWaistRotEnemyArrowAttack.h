// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WaistRotEnemyArrowAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mRandomPredictFrame_s{};
    sead::Vector3f mTargetPos{};
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaistRotEnemyArrowAttack, mRandomPredictFrame_s, 0x2c);
        BOTW_CHECK_OFFSET(WaistRotEnemyArrowAttack, mTargetPos, 0x30);
        BOTW_CHECK_OFFSET(WaistRotEnemyArrowAttack, mTimer, 0x3c);
    }
};
BOTW_CHECK_SIZE(WaistRotEnemyArrowAttack, 0x40);

} // namespace uking::ai
