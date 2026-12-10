// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RequestEventFromMapUnit : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsWaitStartEvent_s{};
    sead::SafeString mASKey_s{};
    sead::SafeString mEventFlowName_m{};
    sead::SafeString mEventFlowEntryName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RequestEventFromMapUnit, mIsWaitStartEvent_s, 0x10);
        BOTW_CHECK_OFFSET(RequestEventFromMapUnit, mASKey_s, 0x14);
        BOTW_CHECK_OFFSET(RequestEventFromMapUnit, mEventFlowName_m, 0x1c);
        BOTW_CHECK_OFFSET(RequestEventFromMapUnit, mEventFlowEntryName_m, 0x24);
    }
};
BOTW_CHECK_SIZE(RequestEventFromMapUnit, 0x2c);

} // namespace uking::action
