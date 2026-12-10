// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossAimBeamWithAS : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xe8);
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PriestBossAimBeamWithAS, mASName_s, 0xf8); }
};
BOTW_CHECK_SIZE(PriestBossAimBeamWithAS, 0x100);

} // namespace uking::action
