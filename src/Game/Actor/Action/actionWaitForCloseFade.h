// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaitForCloseFade : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<be<bool>> mOrClosing_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WaitForCloseFade, mOrClosing_d, 0x10); }
};
BOTW_CHECK_SIZE(WaitForCloseFade, 0x14);

} // namespace uking::action
