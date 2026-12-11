// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WindBoxPlace : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x10);
    u8 mSubobject[0x4]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WindBoxPlace, mSubobject, 0x30); }
};
BOTW_CHECK_SIZE(WindBoxPlace, 0x34);

} // namespace uking::ai
