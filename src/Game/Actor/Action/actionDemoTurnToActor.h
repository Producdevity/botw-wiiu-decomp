// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoTurnToActor : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x24);
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoTurnToActor, mActorName_d, 0x34);
        BOTW_CHECK_OFFSET(DemoTurnToActor, mUniqueName_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(DemoTurnToActor, 0x44);

} // namespace uking::action
