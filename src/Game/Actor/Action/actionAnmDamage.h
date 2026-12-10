// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDamage : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4c);
    sead::SafeString mAS_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnmDamage, mAS_s, 0x5c); }
};
BOTW_CHECK_SIZE(AnmDamage, 0x64);

} // namespace uking::action
