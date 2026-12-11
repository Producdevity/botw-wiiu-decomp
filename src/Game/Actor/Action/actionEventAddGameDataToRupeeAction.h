// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventAddGameDataToRupeeAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsSignInversion_d{};
    sead::SafeString mGameDataIntAddValueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventAddGameDataToRupeeAction, mIsSignInversion_d, 0x10);
        BOTW_CHECK_OFFSET(EventAddGameDataToRupeeAction, mGameDataIntAddValueName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventAddGameDataToRupeeAction, 0x1c);

} // namespace uking::action
