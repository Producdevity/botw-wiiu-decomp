// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Search : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mNoChangeTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(Search, mNoChangeTime_s, 0x18); }
};
BOTW_CHECK_SIZE(Search, 0x1c);

} // namespace uking::action
