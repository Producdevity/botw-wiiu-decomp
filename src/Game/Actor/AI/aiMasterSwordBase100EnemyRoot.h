// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MasterSwordBase100EnemyRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mKillAttentionWaitFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MasterSwordBase100EnemyRoot, mKillAttentionWaitFrame_s, 0x20);
    }
};
BOTW_CHECK_SIZE(MasterSwordBase100EnemyRoot, 0x24);

} // namespace uking::ai
