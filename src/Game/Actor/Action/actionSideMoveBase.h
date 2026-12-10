// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SideMoveBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x80]{};
    gptr<const be<bool>> mLeftMove_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SideMoveBase, mLeftMove_s, 0x90); }
};
BOTW_CHECK_SIZE(SideMoveBase, 0x94);

} // namespace uking::action
