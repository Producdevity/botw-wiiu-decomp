// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventWatchCannonHit : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mWatchFrame_d{};
    sead::SafeString mXLinkKey_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventWatchCannonHit, mWatchFrame_d, 0x10);
        BOTW_CHECK_OFFSET(EventWatchCannonHit, mXLinkKey_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventWatchCannonHit, 0x1c);

} // namespace uking::action
