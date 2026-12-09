// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mRemainsTypeID_s{};
    gptr<const be<bool>> mIsAllowRotAxisX_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsRoot, mRemainsTypeID_s, 0x20);
        BOTW_CHECK_OFFSET(RemainsRoot, mIsAllowRotAxisX_s, 0x24);
    }
};
BOTW_CHECK_SIZE(RemainsRoot, 0x28);

} // namespace uking::ai
