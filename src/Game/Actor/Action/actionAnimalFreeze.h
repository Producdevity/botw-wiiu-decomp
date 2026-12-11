// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalFreeze : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<f32>> mThreshold18{};
    BOTW_PAD(0x1c, 0x4);
    sead::SafeString mASName_s;
    BOTW_PAD(0x28, 0xc);
    be<f32> mTimer34{};
    BOTW_PAD(0x38, 0x4);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalFreeze, mThreshold18, 0x18);
        BOTW_CHECK_OFFSET(AnimalFreeze, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalFreeze, mTimer34, 0x34);
    }
};
BOTW_CHECK_SIZE(AnimalFreeze, 0x3c);

} // namespace uking::action
