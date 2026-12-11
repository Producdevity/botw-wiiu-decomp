// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonBeastWeakPointOn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x0c]{};
    gptr<be<u8>> mIsWeakPointOn{};
    gptr<gptr<void>> mWeakPointObjA{};
    gptr<gptr<void>> mWeakPointObjB{};
    u8 mStatePad2[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointOn, mIsWeakPointOn, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointOn, mWeakPointObjA, 0x20);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointOn, mWeakPointObjB, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastWeakPointOn, 0x2c);

} // namespace uking::action
