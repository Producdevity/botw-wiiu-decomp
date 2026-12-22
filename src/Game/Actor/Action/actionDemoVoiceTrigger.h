// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoVoiceTrigger : public ksys::act::ai::Action {
  public:
    static DemoVoiceTrigger* construct(DemoVoiceTrigger* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsHideCaption_d{};
    sead::SafeString mLabel_d{};
    sead::SafeString mActorInstance_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoVoiceTrigger, mIsHideCaption_d, 0x10);
        BOTW_CHECK_OFFSET(DemoVoiceTrigger, mLabel_d, 0x14);
        BOTW_CHECK_OFFSET(DemoVoiceTrigger, mActorInstance_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(DemoVoiceTrigger, 0x24);

} // namespace uking::action
