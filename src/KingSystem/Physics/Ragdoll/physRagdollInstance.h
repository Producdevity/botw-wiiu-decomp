// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"

namespace ksys::phys {

class RagdollInstance {
  public:
    void* getRagdollParam() const;
    s32 getBoneIndexByModelKey() const;

    BOTW_PAD(0x00, 0x04);
    gptr<u8> mRagdollController;
    gptr<void> mRagdollParam;
};
BOTW_CHECK_OFFSET(RagdollInstance, mRagdollController, 0x04);
BOTW_CHECK_OFFSET(RagdollInstance, mRagdollParam, 0x08);

} // namespace ksys::phys
