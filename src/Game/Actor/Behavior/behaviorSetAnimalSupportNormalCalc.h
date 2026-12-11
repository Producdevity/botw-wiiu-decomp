// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class SetAnimalSupportNormalCalc : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<f32>> mParam14;
    gptr<const be<f32>> mParam18;
    gptr<const sead::Vector3f> mParam1c;
    gptr<const sead::Vector3f> mParam20;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetAnimalSupportNormalCalc, mParam14, 0x14);
        BOTW_CHECK_OFFSET(SetAnimalSupportNormalCalc, mParam18, 0x18);
        BOTW_CHECK_OFFSET(SetAnimalSupportNormalCalc, mParam1c, 0x1c);
        BOTW_CHECK_OFFSET(SetAnimalSupportNormalCalc, mParam20, 0x20);
    }
};
BOTW_CHECK_SIZE(SetAnimalSupportNormalCalc, 0x24);

} // namespace uking::behavior
