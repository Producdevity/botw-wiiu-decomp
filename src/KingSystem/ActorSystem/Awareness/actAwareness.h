// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {
class Heap;
}

namespace ksys::act {

class Awareness {
  public:
    struct TerrorFilter {
        be<u32> flags;
        be<u32> target;
    };
    BOTW_CHECK_SIZE(TerrorFilter, 0x08);

    struct SensorFilter {
        be<u32> flags;
        be<u32> target;
    };
    BOTW_CHECK_SIZE(SensorFilter, 0x08);

    struct SensorFilterBuffer {
        be<s32> params[5];
        be<u32> target;
    };
    BOTW_CHECK_SIZE(SensorFilterBuffer, 0x18);

    template <typename T> struct TreeNode {
        gptr<TreeNode<T>> mLeft;
        gptr<TreeNode<T>> mRight;
        be<u32> mColor;
        T mValue;
#if BOTW_GUEST_LAYOUT
        gptr<const void> mVtable;
#endif
        gptr<void> mSet;
    };

    template <typename T> struct OrderedSet {
        gptr<TreeNode<T>> mRoot;
        gptr<TreeNode<T>> mFreeList;
        gptr<TreeNode<T>> mBuffer;
        be<s32> mCount;
        be<s32> mCapacity;
    };

    bool loadSystemData();

    BOTW_PAD(0x00, 0x84);
    OrderedSet<TerrorFilter> mTerrorFilters;
    OrderedSet<SensorFilter> mSensorFilters;
    OrderedSet<SensorFilterBuffer> mSensorFilterBuffers;
    u8 mFlags;
    BOTW_PAD(0xc1, 0x03);
    gptr<sead::Heap> mHeap;
};

BOTW_CHECK_SIZE(Awareness::TreeNode<Awareness::TerrorFilter>, 0x1c);
BOTW_CHECK_SIZE(Awareness::TreeNode<Awareness::SensorFilter>, 0x1c);
BOTW_CHECK_SIZE(Awareness::TreeNode<Awareness::SensorFilterBuffer>, 0x2c);
BOTW_CHECK_SIZE(Awareness::OrderedSet<Awareness::TerrorFilter>, 0x14);
BOTW_CHECK_OFFSET(Awareness, mTerrorFilters, 0x84);
BOTW_CHECK_OFFSET(Awareness, mSensorFilters, 0x98);
BOTW_CHECK_OFFSET(Awareness, mSensorFilterBuffers, 0xac);
BOTW_CHECK_OFFSET(Awareness, mFlags, 0xc0);
BOTW_CHECK_OFFSET(Awareness, mHeap, 0xc4);

} // namespace ksys::act
