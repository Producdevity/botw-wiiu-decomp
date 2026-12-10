// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiBossHpAction : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mClipIndex_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EventPlayUiBossHpAction, mClipIndex_d, 0x10); }
};
BOTW_CHECK_SIZE(EventPlayUiBossHpAction, 0x14);

} // namespace uking::action
