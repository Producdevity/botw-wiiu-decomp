// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SellPictureBookUIDemo : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<be<s32>> mSellPicturePack_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SellPictureBookUIDemo, mSellPicturePack_d, 0x10);
    }
};
BOTW_CHECK_SIZE(SellPictureBookUIDemo, 0x14);

} // namespace uking::action
