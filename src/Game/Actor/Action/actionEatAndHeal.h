// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EatAndHeal : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x04);
    gptr<void> mTargetLink{};
    BOTW_PAD(0x18, 0x10);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EatAndHeal, mTargetLink, 0x14); }
};
BOTW_CHECK_SIZE(EatAndHeal, 0x28);

} // namespace uking::action
