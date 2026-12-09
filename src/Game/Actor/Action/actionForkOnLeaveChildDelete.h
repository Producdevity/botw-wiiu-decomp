// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkOnLeaveChildDelete : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<bool>> mForceDelete_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkOnLeaveChildDelete, mForceDelete_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkOnLeaveChildDelete, 0x14);

} // namespace uking::action
