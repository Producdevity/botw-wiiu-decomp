// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DynamicFireWood : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x10);
    be<u8> mIsActive{};
    BOTW_PAD(0x21, 0x03);
    be<u8> mShouldDelete{};
    BOTW_PAD(0x25, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DynamicFireWood, mIsActive, 0x20);
        BOTW_CHECK_OFFSET(DynamicFireWood, mShouldDelete, 0x24);
    }
};
BOTW_CHECK_SIZE(DynamicFireWood, 0x28);

} // namespace uking::action
