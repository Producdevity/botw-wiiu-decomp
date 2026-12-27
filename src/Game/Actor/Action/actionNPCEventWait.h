// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCEventWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mTimer{};
    sead::FixedSafeString<32> mPrevASName{sead::SafeString::NoInitTag{}};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCEventWait, mTimer, 0x10);
        BOTW_CHECK_OFFSET(NPCEventWait, mPrevASName, 0x14);
    }
};
BOTW_CHECK_SIZE(NPCEventWait, 0x40);

} // namespace uking::action
