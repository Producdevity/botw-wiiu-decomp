// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayASForTimelineWithSword : public ksys::act::ai::Action {
  public:
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x6c);
    gptr<be<bool>> mIsHold_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayASForTimelineWithSword, mIsHold_d, 0x7c); }
};
BOTW_CHECK_SIZE(PlayASForTimelineWithSword, 0x80);

} // namespace uking::action
