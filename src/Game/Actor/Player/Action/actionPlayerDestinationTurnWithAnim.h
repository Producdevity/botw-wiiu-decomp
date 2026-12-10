// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDestinationTurnWithAnim : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<be<bool>> mIsWaitASFinish_d{};
    gptr<be<bool>> mUsePartBind_d{};
    sead::SafeString mASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerDestinationTurnWithAnim, mIsWaitASFinish_d, 0x24);
        BOTW_CHECK_OFFSET(PlayerDestinationTurnWithAnim, mUsePartBind_d, 0x28);
        BOTW_CHECK_OFFSET(PlayerDestinationTurnWithAnim, mASName_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerDestinationTurnWithAnim, 0x34);

} // namespace uking::action
