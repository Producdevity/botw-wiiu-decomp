// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DeleteInGround : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DeleteInGround, mASName_s, 0x10); }
};
BOTW_CHECK_SIZE(DeleteInGround, 0x18);

} // namespace uking::action
