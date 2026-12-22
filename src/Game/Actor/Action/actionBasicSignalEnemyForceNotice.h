// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BasicSignalEnemyForceNotice : public ksys::act::ai::Action {
  public:
    static BasicSignalEnemyForceNotice* construct(BasicSignalEnemyForceNotice* self,
                                                  const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<s32>> mInterval_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BasicSignalEnemyForceNotice, mInterval_s, 0x14);
    }
};
BOTW_CHECK_SIZE(BasicSignalEnemyForceNotice, 0x18);

} // namespace uking::action
