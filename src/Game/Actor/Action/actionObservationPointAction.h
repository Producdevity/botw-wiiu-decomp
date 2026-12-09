// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ObservationPointAction : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    sead::SafeString mPointName_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ObservationPointAction, mPointName_m, 0x10); }
};
BOTW_CHECK_SIZE(ObservationPointAction, 0x18);

} // namespace uking::action
