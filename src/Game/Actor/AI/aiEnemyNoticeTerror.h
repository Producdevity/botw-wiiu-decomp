// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyNoticeTerror : public ksys::act::ai::Ai {
  public:
    static EnemyNoticeTerror* construct(EnemyNoticeTerror* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWaitTime_s{};
    gptr<const be<f32>> mNoWarnDist_s{};
    gptr<const be<f32>> mNoWarnHeightMin_s{};
    gptr<const be<f32>> mNoWarnHeightMax_s{};
    gptr<const be<f32>> mNoTerrorDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNoticeTerror, mWaitTime_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyNoticeTerror, mNoWarnDist_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyNoticeTerror, mNoWarnHeightMin_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyNoticeTerror, mNoWarnHeightMax_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyNoticeTerror, mNoTerrorDist_s, 0x30);
    }
};
BOTW_CHECK_SIZE(EnemyNoticeTerror, 0x34);

} // namespace uking::ai
