// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkToggleFreeMoving : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mEnterChoice_s{};
    gptr<const be<s32>> mLeaveChoice_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkToggleFreeMoving, mEnterChoice_s, 0x10);
        BOTW_CHECK_OFFSET(ForkToggleFreeMoving, mLeaveChoice_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkToggleFreeMoving, 0x18);

} // namespace uking::action
