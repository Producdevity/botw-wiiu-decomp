// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEndByPartsActorEnd : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    sead::SafeString mPartsKey_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkEndByPartsActorEnd, mPartsKey_s, 0x18); }
};
BOTW_CHECK_SIZE(ForkEndByPartsActorEnd, 0x20);

} // namespace uking::action
