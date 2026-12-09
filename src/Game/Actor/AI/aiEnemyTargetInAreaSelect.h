// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyTargetInAreaSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mLengthXZ_s{};
    gptr<const be<f32>> mLengthMaxY_s{};
    gptr<const be<f32>> mLengthMinY_s{};
    gptr<const sead::Vector3f> mCentOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyTargetInAreaSelect, mLengthXZ_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyTargetInAreaSelect, mLengthMaxY_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyTargetInAreaSelect, mLengthMinY_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyTargetInAreaSelect, mCentOffset_s, 0x30);
    }
};
BOTW_CHECK_SIZE(EnemyTargetInAreaSelect, 0x34);

} // namespace uking::ai
