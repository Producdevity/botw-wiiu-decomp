// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonEntranceASPlay : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    sead::SafeString mSetDgnName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DungeonEntranceASPlay, mSetDgnName_s, 0x24); }
};
BOTW_CHECK_SIZE(DungeonEntranceASPlay, 0x2c);

} // namespace uking::action
