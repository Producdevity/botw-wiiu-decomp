// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ElectricCable : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsDisplayOnUI_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ElectricCable, mIsDisplayOnUI_m, 0x20); }
};
BOTW_CHECK_SIZE(ElectricCable, 0x24);

} // namespace uking::ai
