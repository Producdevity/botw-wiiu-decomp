// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class WarpPlayerToReferenceAnchor : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::Vector3f mPlayerScale{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPlayerToReferenceAnchor, mPlayerScale, 0x10);
    }
};
BOTW_CHECK_SIZE(WarpPlayerToReferenceAnchor, 0x1c);

} // namespace uking::action
