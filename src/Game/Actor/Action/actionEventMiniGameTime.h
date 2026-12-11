// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventMiniGameTime : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mCountMode_d{};
    gptr<be<s32>> mCountStartTime_d{};
    gptr<be<s32>> mMaxTime_d{};
    gptr<be<bool>> mIsShowTimeUI_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventMiniGameTime, mCountMode_d, 0x10);
        BOTW_CHECK_OFFSET(EventMiniGameTime, mCountStartTime_d, 0x14);
        BOTW_CHECK_OFFSET(EventMiniGameTime, mMaxTime_d, 0x18);
        BOTW_CHECK_OFFSET(EventMiniGameTime, mIsShowTimeUI_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EventMiniGameTime, 0x20);

} // namespace uking::action
