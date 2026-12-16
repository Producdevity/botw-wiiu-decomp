// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCAnchorWait : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsRainAnchor_d{};
    gptr<be<bool>> mIsStartSameAS_d{};
    sead::SafeString mASName_d{};
    gptr<ksys::act::Actor> mNpcActor{};
    be<bool> mIsWaiting{};
    BOTW_PAD(0x25, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCAnchorWait, mIsRainAnchor_d, 0x10);
        BOTW_CHECK_OFFSET(NPCAnchorWait, mIsStartSameAS_d, 0x14);
        BOTW_CHECK_OFFSET(NPCAnchorWait, mASName_d, 0x18);
        BOTW_CHECK_OFFSET(NPCAnchorWait, mNpcActor, 0x20);
        BOTW_CHECK_OFFSET(NPCAnchorWait, mIsWaiting, 0x24);
    }
};
BOTW_CHECK_SIZE(NPCAnchorWait, 0x28);

} // namespace uking::action
