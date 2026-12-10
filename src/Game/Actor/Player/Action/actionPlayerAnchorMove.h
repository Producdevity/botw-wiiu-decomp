// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerAnchorMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    sead::SafeString mUniqueName_d{};
    sead::SafeString mAnchorName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerAnchorMove, mUniqueName_d, 0x40);
        BOTW_CHECK_OFFSET(PlayerAnchorMove, mAnchorName_d, 0x48);
    }
};
BOTW_CHECK_SIZE(PlayerAnchorMove, 0x50);

} // namespace uking::action
