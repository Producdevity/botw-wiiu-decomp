// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayASForTimeline : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x68);
    gptr<be<s32>> mClipIndex_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayASForTimeline, mClipIndex_d, 0x78); }
};
BOTW_CHECK_SIZE(PlayASForTimeline, 0x7c);

} // namespace uking::action
