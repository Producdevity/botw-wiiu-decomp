// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OctarockReaction : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<bool>> mIsWigBreackByGust_s{};
    gptr<void> mOctarockFormChangeUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockReaction, mIsWigBreackByGust_s, 0x3c);
        BOTW_CHECK_OFFSET(OctarockReaction, mOctarockFormChangeUnit_a, 0x40);
    }
};
BOTW_CHECK_SIZE(OctarockReaction, 0x44);

} // namespace uking::ai
