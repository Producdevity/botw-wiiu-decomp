// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventIncreaseRupeeAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mValue_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EventIncreaseRupeeAction, mValue_d, 0x10); }
};
BOTW_CHECK_SIZE(EventIncreaseRupeeAction, 0x14);

} // namespace uking::action
