// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RailMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x24);
    sead::SafeString mRailName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RailMove, mRailName_d, 0x34); }
};
BOTW_CHECK_SIZE(RailMove, 0x3c);

} // namespace uking::action
