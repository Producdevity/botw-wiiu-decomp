// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSwapPartsItemFromDropTable : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    sead::SafeString mPartsKey0_s{};
    sead::SafeString mPartsKey1_s{};
    sead::SafeString mPartsKey2_s{};
    sead::SafeString mPartsKey3_s{};
    sead::SafeString mPartsKey4_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSwapPartsItemFromDropTable, mPartsKey0_s, 0x18);
        BOTW_CHECK_OFFSET(ForkSwapPartsItemFromDropTable, mPartsKey1_s, 0x20);
        BOTW_CHECK_OFFSET(ForkSwapPartsItemFromDropTable, mPartsKey2_s, 0x28);
        BOTW_CHECK_OFFSET(ForkSwapPartsItemFromDropTable, mPartsKey3_s, 0x30);
        BOTW_CHECK_OFFSET(ForkSwapPartsItemFromDropTable, mPartsKey4_s, 0x38);
    }
};
BOTW_CHECK_SIZE(ForkSwapPartsItemFromDropTable, 0x40);

} // namespace uking::action
