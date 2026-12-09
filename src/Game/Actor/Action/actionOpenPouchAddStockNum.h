// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenPouchAddStockNum : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mType_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OpenPouchAddStockNum, mType_d, 0x10); }
};
BOTW_CHECK_SIZE(OpenPouchAddStockNum, 0x14);

} // namespace uking::action
