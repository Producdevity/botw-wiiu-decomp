// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveWithDynAS : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x80);
    sead::SafeString mASName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(MoveWithDynAS, mASName_d, 0x90); }
};
BOTW_CHECK_SIZE(MoveWithDynAS, 0x98);

} // namespace uking::action
