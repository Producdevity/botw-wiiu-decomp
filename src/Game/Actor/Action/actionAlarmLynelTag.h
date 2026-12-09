// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AlarmLynelTag : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mAlarmPoint_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AlarmLynelTag, mAlarmPoint_m, 0x10); }
};
BOTW_CHECK_SIZE(AlarmLynelTag, 0x14);

} // namespace uking::action
