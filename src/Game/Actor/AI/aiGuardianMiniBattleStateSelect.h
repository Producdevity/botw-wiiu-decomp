// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniBattleStateSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<f32>> mSecondLifeRatio_s{};
    gptr<const be<f32>> mFinalLifeRatio_s{};
    gptr<const be<bool>> mIsEnterOnly_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBattleStateSelect, mSecondLifeRatio_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianMiniBattleStateSelect, mFinalLifeRatio_s, 0x24);
        BOTW_CHECK_OFFSET(GuardianMiniBattleStateSelect, mIsEnterOnly_s, 0x28);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBattleStateSelect, 0x2c);

} // namespace uking::ai
