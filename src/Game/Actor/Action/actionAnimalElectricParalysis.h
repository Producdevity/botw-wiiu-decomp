// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalElectricParalysis : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x10];
    sead::SafeString mASName_s;
    BOTW_PAD(0x28, 0x14);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnimalElectricParalysis, mASName_s, 0x20); }
};
BOTW_CHECK_SIZE(AnimalElectricParalysis, 0x3c);

} // namespace uking::action
