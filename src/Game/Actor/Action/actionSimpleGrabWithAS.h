// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SimpleGrabWithAS : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SimpleGrabWithAS, mASName_s, 0x28); }
};
BOTW_CHECK_SIZE(SimpleGrabWithAS, 0x30);

} // namespace uking::action
