// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenMessageDialogWithSkelAnm : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x38);
    sead::SafeString mAnimName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenMessageDialogWithSkelAnm, mAnimName_d, 0x48);
    }
};
BOTW_CHECK_SIZE(OpenMessageDialogWithSkelAnm, 0x50);

} // namespace uking::action
