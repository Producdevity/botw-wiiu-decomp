// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "filedevice/seadFileDevice.h"

namespace sead {

// Gives access to the files of the host PC of a development kit.
class NinHostIOFileDevice : public FileDevice {
  public:
    // Allocates the object when `self` is null.
    static NinHostIOFileDevice* construct(NinHostIOFileDevice* self);

    BOTW_PAD(0x0, 0x1c);
    be<u32> mDisposerVtable;
    BOTW_PAD(0x20, 0x30);
    be<u32> mVtable;
    BOTW_PAD(0x54, 0x1c);
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(NinHostIOFileDevice, 0x70);
#endif

} // namespace sead
