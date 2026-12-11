// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventOpenGetDemo : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsInvalidOpenPouch_d{};
    be<u8> mIsOpened{};
    be<u8> mIsWaitingClose{};
    BOTW_PAD(0x16, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventOpenGetDemo, mIsInvalidOpenPouch_d, 0x10);
        BOTW_CHECK_OFFSET(EventOpenGetDemo, mIsOpened, 0x14);
        BOTW_CHECK_OFFSET(EventOpenGetDemo, mIsWaitingClose, 0x15);
    }
};
BOTW_CHECK_SIZE(EventOpenGetDemo, 0x18);

} // namespace uking::action
