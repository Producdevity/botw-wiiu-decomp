// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqRandomRepeat : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mMinActionNum_s{};
    gptr<const be<s32>> mMaxActionNum_s{};
    gptr<const be<bool>> mIsEndChangeable_s{};
    be<s32> mActionNum{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqRandomRepeat, mMinActionNum_s, 0x20);
        BOTW_CHECK_OFFSET(SeqRandomRepeat, mMaxActionNum_s, 0x24);
        BOTW_CHECK_OFFSET(SeqRandomRepeat, mIsEndChangeable_s, 0x28);
        BOTW_CHECK_OFFSET(SeqRandomRepeat, mActionNum, 0x2c);
    }
};
BOTW_CHECK_SIZE(SeqRandomRepeat, 0x30);

} // namespace uking::ai
