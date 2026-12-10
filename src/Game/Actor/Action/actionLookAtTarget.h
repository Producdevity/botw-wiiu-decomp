// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LookAtTarget : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(LookAtTarget, mASKeyName_s, 0x60); }
};
BOTW_CHECK_SIZE(LookAtTarget, 0x68);

} // namespace uking::action
