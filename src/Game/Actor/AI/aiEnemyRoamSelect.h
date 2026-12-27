// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRoamSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool isFinished() const;
    bool isFailed() const;
    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mHideGrassHeight_s{};
    gptr<const be<f32>> mNotReturnDist_s{};
    gptr<sead::Vector3f> mCentralPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRoamSelect, mHideGrassHeight_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRoamSelect, mNotReturnDist_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRoamSelect, mCentralPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(EnemyRoamSelect, 0x2c);

} // namespace uking::ai
