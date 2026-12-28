// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"

namespace ksys::res {

class AnimInfo : public ParamIOResource {
  public:
    struct Matrix34f {
        be<f32> m[3][4];
    };
    BOTW_CHECK_SIZE(Matrix34f, 0x30);

    struct Anim {
        sead::SafeString name;
        sead::Vector3f scale;
    };
    BOTW_CHECK_SIZE(Anim, 0x14);
    BOTW_CHECK_OFFSET(Anim, scale, 0x08);

    struct SwordBlur {
        be<s32> frame_num;
        be<s32> start;
        be<s32> end;
        gptr<Matrix34f> frames;
        gptr<Matrix34f> frames2;
        sead::SafeString name;
    };
    BOTW_CHECK_SIZE(SwordBlur, 0x1c);
    BOTW_CHECK_OFFSET(SwordBlur, frames, 0x0c);
    BOTW_CHECK_OFFSET(SwordBlur, frames2, 0x10);
    BOTW_CHECK_OFFSET(SwordBlur, name, 0x14);

    struct SwordBlurInfo {
        gptr<void> heap;
        be<s32> num_entries;
        gptr<SwordBlur> entries;
    };
    BOTW_CHECK_SIZE(SwordBlurInfo, 0x0c);

    bool parse_(u8* data, u32 size, void* heap);

    sead::Buffer<Anim> mAnims;
    gptr<SwordBlurInfo> mSwordBlurInfo;
};
BOTW_CHECK_SIZE(AnimInfo, 0x24c);
BOTW_CHECK_OFFSET(AnimInfo, mAnims, 0x240);
BOTW_CHECK_OFFSET(AnimInfo, mSwordBlurInfo, 0x248);

} // namespace ksys::res
