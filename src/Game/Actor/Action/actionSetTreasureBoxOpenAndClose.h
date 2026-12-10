// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetTreasureBoxOpenAndClose : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<be<s32>> mIsSetOpen_d{};
    gptr<be<bool>> mIsOpenTreasureBox_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetTreasureBoxOpenAndClose, mIsSetOpen_d, 0x10);
        BOTW_CHECK_OFFSET(SetTreasureBoxOpenAndClose, mIsOpenTreasureBox_a, 0x14);
    }
};
BOTW_CHECK_SIZE(SetTreasureBoxOpenAndClose, 0x18);

} // namespace uking::action
