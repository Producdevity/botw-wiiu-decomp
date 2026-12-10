// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetMaterialVisible : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsVisible_s{};
    sead::SafeString mMaterialName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetMaterialVisible, mIsVisible_s, 0x10);
        BOTW_CHECK_OFFSET(SetMaterialVisible, mMaterialName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(SetMaterialVisible, 0x1c);

} // namespace uking::action
