// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonSmallDamage : public ksys::act::ai::Action {
  public:
    void calc_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    sead::SafeString mUpAS_s{};
    sead::SafeString mAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonSmallDamage, mUpAS_s, 0x5c);
        BOTW_CHECK_OFFSET(GanonSmallDamage, mAS_s, 0x64);
    }
};
BOTW_CHECK_SIZE(GanonSmallDamage, 0x6c);

} // namespace uking::action
