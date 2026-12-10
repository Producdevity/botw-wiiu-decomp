// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AtAndBodyOnWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    sead::SafeString mBodyName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AtAndBodyOnWait, mBodyName_s, 0x14); }
};
BOTW_CHECK_SIZE(AtAndBodyOnWait, 0x1c);

} // namespace uking::action
