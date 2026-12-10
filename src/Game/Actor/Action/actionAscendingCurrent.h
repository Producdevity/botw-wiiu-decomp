// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AscendingCurrent : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool hasUpdateForPreDeleteCb();

  protected:
    gptr<const be<f32>> mWindSpeed_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AscendingCurrent, mWindSpeed_s, 0x10); }
};
BOTW_CHECK_SIZE(AscendingCurrent, 0x14);

} // namespace uking::action
