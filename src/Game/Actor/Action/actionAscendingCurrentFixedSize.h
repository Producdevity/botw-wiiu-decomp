// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AscendingCurrentFixedSize : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<bool>> mDisableInDemo_s{};
    gptr<const sead::Vector3f> mSize_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AscendingCurrentFixedSize, mDisableInDemo_s, 0x4c);
        BOTW_CHECK_OFFSET(AscendingCurrentFixedSize, mSize_s, 0x50);
    }
};
BOTW_CHECK_SIZE(AscendingCurrentFixedSize, 0x54);

} // namespace uking::action
