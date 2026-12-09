// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiActorName : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mClipIndex_d{};
    gptr<be<s32>> mActorType_d{};
    sead::SafeString mActorName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPlayUiActorName, mClipIndex_d, 0x10);
        BOTW_CHECK_OFFSET(EventPlayUiActorName, mActorType_d, 0x14);
        BOTW_CHECK_OFFSET(EventPlayUiActorName, mActorName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventPlayUiActorName, 0x20);

} // namespace uking::action
