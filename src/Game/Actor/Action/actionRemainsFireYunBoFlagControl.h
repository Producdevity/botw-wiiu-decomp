// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsFireYunBoFlagControl : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mRemainsFireYunBoFlagType_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireYunBoFlagControl, mRemainsFireYunBoFlagType_m, 0x10);
    }
};
BOTW_CHECK_SIZE(RemainsFireYunBoFlagControl, 0x14);

} // namespace uking::action
