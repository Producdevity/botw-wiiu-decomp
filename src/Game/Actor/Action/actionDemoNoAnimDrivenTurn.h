// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoNoAnimDrivenTurn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x6c);
    gptr<be<s32>> mObjectId_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoNoAnimDrivenTurn, mObjectId_d, 0x7c);
        BOTW_CHECK_OFFSET(DemoNoAnimDrivenTurn, mActorName_d, 0x80);
        BOTW_CHECK_OFFSET(DemoNoAnimDrivenTurn, mUniqueName_d, 0x88);
    }
};
BOTW_CHECK_SIZE(DemoNoAnimDrivenTurn, 0x90);

} // namespace uking::action
