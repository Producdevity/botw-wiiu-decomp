// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeScene : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x18);
    gptr<be<s32>> mFadeType_d{};
    sead::SafeString mWarpDestMapName_d{};
    sead::SafeString mWarpDestPosName_d{};
    BOTW_PAD(0x3c, 0x04);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeScene, mFadeType_d, 0x28);
        BOTW_CHECK_OFFSET(ChangeScene, mWarpDestMapName_d, 0x2c);
        BOTW_CHECK_OFFSET(ChangeScene, mWarpDestPosName_d, 0x34);
    }
};
BOTW_CHECK_SIZE(ChangeScene, 0x40);

} // namespace uking::action
