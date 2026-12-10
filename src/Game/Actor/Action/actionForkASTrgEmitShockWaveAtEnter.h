// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgEmitShockWaveAtEnter : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x54);
    gptr<const sead::Vector3f> mOffsetPos_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgEmitShockWaveAtEnter, mOffsetPos_s, 0x64);
    }
};
BOTW_CHECK_SIZE(ForkASTrgEmitShockWaveAtEnter, 0x68);

} // namespace uking::action
