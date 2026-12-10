// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SideWalk : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x84);
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SideWalk, mIsIgnoreSameAS_s, 0x94);
        BOTW_CHECK_OFFSET(SideWalk, mASKeyName_s, 0x98);
    }
};
BOTW_CHECK_SIZE(SideWalk, 0xa0);

} // namespace uking::action
