// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCLerpDynAS : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x68);
    sead::SafeString mDynASName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCLerpDynAS, mDynASName_d, 0x78); }
};
BOTW_CHECK_SIZE(NPCLerpDynAS, 0x80);

} // namespace uking::action
