// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CommonPickedItem : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mCanGetOnBurning_s{};
    gptr<const be<bool>> mIsControlNoticeDo_s{};
    sead::SafeString mGetAttKeyName_s{};
    gptr<const be<bool>> mIsPlayerPut_m{};
    sead::SafeString mDropTable_m{};
    sead::SafeString mDropActor_m{};
    gptr<be<s32>> mGetNumLeft_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CommonPickedItem, mCanGetOnBurning_s, 0x20);
        BOTW_CHECK_OFFSET(CommonPickedItem, mIsControlNoticeDo_s, 0x24);
        BOTW_CHECK_OFFSET(CommonPickedItem, mGetAttKeyName_s, 0x28);
        BOTW_CHECK_OFFSET(CommonPickedItem, mIsPlayerPut_m, 0x30);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropTable_m, 0x34);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropActor_m, 0x3c);
        BOTW_CHECK_OFFSET(CommonPickedItem, mGetNumLeft_a, 0x44);
    }
};
BOTW_CHECK_SIZE(CommonPickedItem, 0x48);

} // namespace uking::ai
