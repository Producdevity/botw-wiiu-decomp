// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RequestEvent : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsSelfEvent_s{};
    gptr<const be<bool>> mIsAddEntrySelfName_s{};
    gptr<const be<bool>> mIsLoadEvent_s{};
    gptr<const be<bool>> mIsPauseOtherActors_s{};
    gptr<const be<bool>> mIsWaitRun_s{};
    sead::SafeString mEventName_s{};
    sead::SafeString mEntryPointName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RequestEvent, mIsSelfEvent_s, 0x10);
        BOTW_CHECK_OFFSET(RequestEvent, mIsAddEntrySelfName_s, 0x14);
        BOTW_CHECK_OFFSET(RequestEvent, mIsLoadEvent_s, 0x18);
        BOTW_CHECK_OFFSET(RequestEvent, mIsPauseOtherActors_s, 0x1c);
        BOTW_CHECK_OFFSET(RequestEvent, mIsWaitRun_s, 0x20);
        BOTW_CHECK_OFFSET(RequestEvent, mEventName_s, 0x24);
        BOTW_CHECK_OFFSET(RequestEvent, mEntryPointName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(RequestEvent, 0x34);

} // namespace uking::action
