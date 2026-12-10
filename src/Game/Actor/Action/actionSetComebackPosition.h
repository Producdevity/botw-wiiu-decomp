// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetComebackPosition : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc);
    gptr<const be<f32>> mAngleY_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SetComebackPosition, mAngleY_m, 0x1c); }
};
BOTW_CHECK_SIZE(SetComebackPosition, 0x20);

} // namespace uking::action
