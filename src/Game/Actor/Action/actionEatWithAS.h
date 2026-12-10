// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EatWithAS : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc);
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EatWithAS, mASName_s, 0x1c); }
};
BOTW_CHECK_SIZE(EatWithAS, 0x24);

} // namespace uking::action
