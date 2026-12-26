// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FireWood : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x10);
    be<u8> mIsLit{};
    BOTW_PAD(0x21, 0x03);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(FireWood, mIsLit, 0x20); }
};
BOTW_CHECK_SIZE(FireWood, 0x24);

} // namespace uking::action
