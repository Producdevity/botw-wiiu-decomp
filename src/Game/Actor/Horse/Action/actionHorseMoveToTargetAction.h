// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseMoveToTargetAction : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<const be<bool>> mIsCancelRequestedPathFirst_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseMoveToTargetAction, mIsCancelRequestedPathFirst_s, 0x40);
        BOTW_CHECK_OFFSET(HorseMoveToTargetAction, mTargetPos_d, 0x44);
    }
};
BOTW_CHECK_SIZE(HorseMoveToTargetAction, 0x48);

} // namespace uking::action
