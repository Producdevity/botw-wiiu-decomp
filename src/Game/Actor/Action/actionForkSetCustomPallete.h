// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSetCustomPallete : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mPalleteType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkSetCustomPallete, mPalleteType_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkSetCustomPallete, 0x14);

} // namespace uking::action
