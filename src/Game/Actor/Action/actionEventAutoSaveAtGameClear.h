// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventAutoSaveAtGameClear : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mRestartYDegree_d{};
    sead::SafeString mGameClearFlag_d{};
    gptr<sead::Vector3f> mRestartPoint_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventAutoSaveAtGameClear, mRestartYDegree_d, 0x10);
        BOTW_CHECK_OFFSET(EventAutoSaveAtGameClear, mGameClearFlag_d, 0x14);
        BOTW_CHECK_OFFSET(EventAutoSaveAtGameClear, mRestartPoint_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EventAutoSaveAtGameClear, 0x20);

} // namespace uking::action
