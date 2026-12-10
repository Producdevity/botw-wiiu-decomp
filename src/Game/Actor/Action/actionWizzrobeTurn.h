// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WizzrobeTurn : public ksys::act::ai::Action {
  public:
    void calc_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x64]{};
    gptr<const be<bool>> mIsWaitASFinish_s{};
    gptr<const be<bool>> mSucEndWithASFinish_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeTurn, mIsWaitASFinish_s, 0x74);
        BOTW_CHECK_OFFSET(WizzrobeTurn, mSucEndWithASFinish_s, 0x78);
    }
};
BOTW_CHECK_SIZE(WizzrobeTurn, 0x7c);

} // namespace uking::action
