// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace xlink2 {

struct ResourceParamLayout {
    be<u32> mUnk00;
    be<u32> mUnk04;
    be<u32> mUnk08;
    be<u32> mCount3;
    be<u32> mCount4;
    be<u32> mCount5;
    be<u32> mCount6;
    be<u32> mCount7;
    be<u32> mCount8;
    be<u32> mOverrideCount;
    be<u32> mOffset28;
    be<u32> mOffset2c;
    be<u32> mOffset30;
    be<u32> mOffset34;
    be<u32> mOffset38;
    be<u32> mOffset3c;
    be<u32> mOffset40;
    be<u32> mOffset44;
    be<u32> mOffset48;
    be<u32> mOffset4c;
};
BOTW_CHECK_SIZE(ResourceParamLayout, 0x50);

struct ResourceParamSource {
    gptr<const be<u32>> mPrimary;
    gptr<const be<u32>> mFallback;
    be<u32> mBaseOffset;
    be<u32> mOverrideCount;
};
BOTW_CHECK_SIZE(ResourceParamSource, 0x10);

void initResourceParamLayout(ResourceParamLayout* dst, const ResourceParamSource* src) {
    const be<u32>* p0 = src->mPrimary;
    const be<u32>* p1 = src->mFallback;
    auto pick = [p0, p1](u32 idx0, u32 idx1) -> u32 {
        return p0 != nullptr ? static_cast<u32>(p0[idx0]) : static_cast<u32>(p1[idx1]);
    };

    dst->mUnk00 = pick(3, 1);
    dst->mUnk04 = pick(4, 2);
    dst->mUnk08 = pick(5, 3);
    dst->mCount3 = pick(8, 6);
    dst->mCount4 = pick(9, 7);
    dst->mCount5 = pick(10, 8);
    dst->mCount6 = pick(11, 9);
    dst->mCount7 = pick(12, 10);

    dst->mCount8 = pick(13, 11);
    if (static_cast<u32>(dst->mUnk04) != 0u) {
        dst->mOverrideCount = src->mOverrideCount;
    }

    const u32 base = src->mBaseOffset;
    if (static_cast<u32>(dst->mUnk08) != 0u) {
        dst->mOffset28 = pick(6, 4) + base;
    }

    u32 cur = pick(7, 5) + base;
    if (static_cast<u32>(dst->mCount3) != 0u) {
        dst->mOffset2c = cur;
    }
    cur += static_cast<u32>(dst->mCount3) << 2;
    if (static_cast<u32>(dst->mCount4) != 0u) {
        dst->mOffset30 = cur;
    }
    cur += static_cast<u32>(dst->mCount4) << 2;
    if (static_cast<u32>(dst->mCount5) != 0u) {
        dst->mOffset34 = cur;
    }
    cur += static_cast<u32>(dst->mCount5) << 2;
    if (static_cast<u32>(dst->mCount6) != 0u) {
        dst->mOffset38 = cur;
    }
    cur += static_cast<u32>(dst->mCount6) << 3;
    if (static_cast<u32>(dst->mCount7) != 0u) {
        dst->mOffset3c = cur;
    }
    cur += static_cast<u32>(dst->mCount7) * 20u;
    if (static_cast<u32>(dst->mCount8) != 0u) {
        dst->mOffset40 = cur;
    }

    dst->mOffset48 = pick(14, 12) + base;
    dst->mOffset44 = pick(16, 15) + base;
    dst->mOffset4c = pick(17, 16) + base;
}

BOTW_EXPORT(0x03ba45c8, &initResourceParamLayout);

} // namespace xlink2
