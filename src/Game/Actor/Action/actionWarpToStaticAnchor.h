// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpToStaticAnchor : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mAnchorName_d{};
    sead::SafeString mUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpToStaticAnchor, mAnchorName_d, 0x10);
        BOTW_CHECK_OFFSET(WarpToStaticAnchor, mUniqueName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(WarpToStaticAnchor, 0x20);

} // namespace uking::action
