// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::res {
class AIProgram;
class GParamList;
} // namespace ksys::res

namespace ksys::act {

class ActorParam {
  public:
    struct Resources {
        BOTW_PAD(0x00, 0x0c);
        gptr<res::AIProgram> mAIProgram;
        gptr<res::GParamList> mGParamList;
    };
    BOTW_CHECK_OFFSET(Resources, mAIProgram, 0x0c);

    const Resources& getRes() const { return mRes; }

    bool setPriority(const sead::SafeString& priority_name);

    BOTW_PAD(0x00, 0x60);
    be<s32> mPriority;
    be<u32> mActiveBufferIdx;
    Resources mRes;
};
BOTW_CHECK_OFFSET(ActorParam, mPriority, 0x60);
BOTW_CHECK_OFFSET(ActorParam, mRes, 0x68);

} // namespace ksys::act
