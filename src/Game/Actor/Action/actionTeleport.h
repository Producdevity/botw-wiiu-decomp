// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include <math/seadVector.h>

namespace uking::action {

class Teleport : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x38);
    gptr<const be<f32>> mDistXZ_s{};
    gptr<const be<f32>> mDistY_s{};
    BOTW_PAD(0x50, 0xc);
    sead::Vector3f mOffset5c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Teleport, mDistXZ_s, 0x48);
        BOTW_CHECK_OFFSET(Teleport, mDistY_s, 0x4c);
        BOTW_CHECK_OFFSET(Teleport, mOffset5c, 0x5c);
    }
};
BOTW_CHECK_SIZE(Teleport, 0x68);

} // namespace uking::action
