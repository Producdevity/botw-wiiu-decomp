// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TimeredASPlay : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x1c);
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TimeredASPlay, mASName_s, 0x2c); }
};
BOTW_CHECK_SIZE(TimeredASPlay, 0x34);

} // namespace uking::action
