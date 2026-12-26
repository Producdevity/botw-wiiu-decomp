// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenItemDownloadDemo : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    gptr<be<s32>> mItemType_d{};
    gptr<be<bool>> mIsEquip_d{};
    gptr<be<bool>> mIsPowerUp_d{};
    gptr<be<bool>> mIsPlayerClose_d{};
    u8 mIsDemoStarted{};
    u8 mPad21[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenItemDownloadDemo, mItemType_d, 0x10);
        BOTW_CHECK_OFFSET(OpenItemDownloadDemo, mIsEquip_d, 0x14);
        BOTW_CHECK_OFFSET(OpenItemDownloadDemo, mIsPowerUp_d, 0x18);
        BOTW_CHECK_OFFSET(OpenItemDownloadDemo, mIsPlayerClose_d, 0x1c);
        BOTW_CHECK_OFFSET(OpenItemDownloadDemo, mIsDemoStarted, 0x20);
    }
};
BOTW_CHECK_SIZE(OpenItemDownloadDemo, 0x24);

} // namespace uking::action
