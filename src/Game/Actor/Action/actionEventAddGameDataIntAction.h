// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventAddGameDataIntAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsSignInversion_d{};
    sead::SafeString mGameDataIntDstName_d{};
    sead::SafeString mGameDataIntSrcName_d{};
    be<u8> mPending24{};
    BOTW_PAD(0x25, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventAddGameDataIntAction, mIsSignInversion_d, 0x10);
        BOTW_CHECK_OFFSET(EventAddGameDataIntAction, mGameDataIntDstName_d, 0x14);
        BOTW_CHECK_OFFSET(EventAddGameDataIntAction, mGameDataIntSrcName_d, 0x1c);
        BOTW_CHECK_OFFSET(EventAddGameDataIntAction, mPending24, 0x24);
    }
};
BOTW_CHECK_SIZE(EventAddGameDataIntAction, 0x28);

} // namespace uking::action
