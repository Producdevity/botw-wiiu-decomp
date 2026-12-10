// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaBase : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<bool>> mEnableCharacterOn_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AreaBase, mEnableCharacterOn_m, 0x10); }
};
BOTW_CHECK_SIZE(AreaBase, 0x14);

} // namespace uking::action
