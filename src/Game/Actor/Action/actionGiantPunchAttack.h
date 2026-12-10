// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantPunchAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x5c);
    sead::SafeString mCoBodyName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GiantPunchAttack, mCoBodyName_s, 0x6c); }
};
BOTW_CHECK_SIZE(GiantPunchAttack, 0x74);

} // namespace uking::action
