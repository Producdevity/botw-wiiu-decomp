// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpPlayerToAnchor : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x44);
    sead::SafeString mUniqueName_d{};
    sead::SafeString mAnchorName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPlayerToAnchor, mUniqueName_d, 0x54);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchor, mAnchorName_d, 0x5c);
    }
};
BOTW_CHECK_SIZE(WarpPlayerToAnchor, 0x64);

} // namespace uking::action
