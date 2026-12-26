// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AtOnWait : public ksys::act::ai::Action {
  public:
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAtkAttrType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AtOnWait, mAtkAttrType_s, 0x10); }
};
BOTW_CHECK_SIZE(AtOnWait, 0x14);

} // namespace uking::action
