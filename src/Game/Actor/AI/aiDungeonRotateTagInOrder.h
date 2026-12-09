// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonRotateTagInOrder : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<bool>> mRotateTurnOn_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateTagInOrder, mRotateTurnOn_s, 0x24);
    }
};
BOTW_CHECK_SIZE(DungeonRotateTagInOrder, 0x28);

} // namespace uking::ai
