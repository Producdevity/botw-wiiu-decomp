// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DRCAppNoUseTag : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mDRCAppNoUseCause_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DRCAppNoUseTag, mDRCAppNoUseCause_m, 0x10); }
};
BOTW_CHECK_SIZE(DRCAppNoUseTag, 0x14);

} // namespace uking::action
