// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwimEnemyAnmBackBlownOff : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x28);
    gptr<const be<f32>> mRotSpeed_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SwimEnemyAnmBackBlownOff, mRotSpeed_s, 0x38); }
};
BOTW_CHECK_SIZE(SwimEnemyAnmBackBlownOff, 0x3c);

} // namespace uking::action
