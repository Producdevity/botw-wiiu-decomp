// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqTrgPartsNotice : public ksys::act::ai::Action {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<bool>> mIsFinishByNoNoticeActionEnd_s{};
    sead::SafeString mPartsName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqTrgPartsNotice, mIsFinishByNoNoticeActionEnd_s, 0x2c);
        BOTW_CHECK_OFFSET(SeqTrgPartsNotice, mPartsName_s, 0x30);
    }
};
BOTW_CHECK_SIZE(SeqTrgPartsNotice, 0x38);

} // namespace uking::ai
