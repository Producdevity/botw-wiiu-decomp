// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GetUpMoveAnmDriven : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xf0);
    sead::SafeString mTargetBoneName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GetUpMoveAnmDriven, mTargetBoneName_s, 0x100); }
};
BOTW_CHECK_SIZE(GetUpMoveAnmDriven, 0x108);

} // namespace uking::action
