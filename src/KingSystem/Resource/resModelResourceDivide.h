// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

struct ByamlIterBuf {
    gptr<const u8> mData;
    gptr<const u8> mRootNode;
};
BOTW_CHECK_SIZE(ByamlIterBuf, 0x08);

class ModelResourceDivide {
  public:
    void init(sead::Heap* heap);
    const char* getModelResource(const sead::SafeString& model_name,
                                 const sead::SafeString& fmdb_name) const;

    BOTW_PAD(0x00, 0x10);
    gptr<ByamlIterBuf> mIter;
    u8 mHandle[0x30];
};
BOTW_CHECK_OFFSET(ModelResourceDivide, mIter, 0x10);
BOTW_CHECK_OFFSET(ModelResourceDivide, mHandle, 0x14);

} // namespace ksys::res
