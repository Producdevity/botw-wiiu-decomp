// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NoticeTurn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<s32>> mNoDoubleNoticeTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NoticeTurn, mNoDoubleNoticeTime_s, 0x4c); }
};
BOTW_CHECK_SIZE(NoticeTurn, 0x50);

} // namespace uking::action
