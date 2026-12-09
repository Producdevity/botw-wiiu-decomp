// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CollaboShootingStarAreaTag : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
    sead::SafeString mcollaboSSFalloutFlagName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CollaboShootingStarAreaTag, mcollaboSSFalloutFlagName_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(CollaboShootingStarAreaTag, 0x24);

} // namespace uking::action
