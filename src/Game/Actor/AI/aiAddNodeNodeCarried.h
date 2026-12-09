// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AddNodeNodeCarried : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc0]{};
    sead::SafeString mMyNode_s{};
    gptr<const sead::Vector3f> mNodeRotOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddNodeNodeCarried, mMyNode_s, 0xe0);
        BOTW_CHECK_OFFSET(AddNodeNodeCarried, mNodeRotOffset_s, 0xe8);
    }
};
BOTW_CHECK_SIZE(AddNodeNodeCarried, 0xec);

} // namespace uking::ai
