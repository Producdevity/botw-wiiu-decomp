// Adapted from open-ead/agl (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/mem.h"

namespace agl::utl {

struct ResParameterData {
    u32 getParameterNameHash() const { return static_cast<u32>(mNameHash); }
    u32 getOffset() const { return 4u * (static_cast<u32>(mOffsetAndType) & 0xFFFFFFu); }
    u32 getType() const { return static_cast<u32>(mOffsetAndType) >> 24; }

    be<u32> mNameHash;
    be<u32> mOffsetAndType;
};
BOTW_CHECK_SIZE(ResParameterData, 0x08);
BOTW_CHECK_OFFSET(ResParameterData, mNameHash, 0x00);
BOTW_CHECK_OFFSET(ResParameterData, mOffsetAndType, 0x04);

struct ResParameter {
    ResParameterData* ptr() const { return mPtr; }
    u32 getDataSize() const;

    gptr<ResParameterData> mPtr;
};
BOTW_CHECK_SIZE(ResParameter, 0x04);

struct ResParameterObjData {
    u32 getParameterObjNameHash() const { return static_cast<u32>(mNameHash); }
    u32 getParametersOffset() const {
        return 4u * (static_cast<u32>(mParamOffsetAndNum) & 0xFFFFu);
    }
    u16 getNumParameters() const {
        return static_cast<u16>(static_cast<u32>(mParamOffsetAndNum) >> 16);
    }

    be<u32> mNameHash;
    be<u32> mParamOffsetAndNum;
};
BOTW_CHECK_SIZE(ResParameterObjData, 0x08);
BOTW_CHECK_OFFSET(ResParameterObjData, mNameHash, 0x00);
BOTW_CHECK_OFFSET(ResParameterObjData, mParamOffsetAndNum, 0x04);

struct ResParameterObj {
    ResParameterObj() : mPtr(nullptr) {}
    explicit ResParameterObj(ResParameterObjData* p) : mPtr(p) {}

    ResParameterObjData* ptr() const { return mPtr; }
    u32 getParameterObjNameHash() const { return ptr()->getParameterObjNameHash(); }
    s32 searchIndex(u32 param_hash) const;

    gptr<ResParameterObjData> mPtr;
};
BOTW_CHECK_SIZE(ResParameterObj, 0x04);

struct ResParameterListData {
    u32 getParameterListNameHash() const { return static_cast<u32>(mNameHash); }
    u32 getListsOffset() const { return 4u * (static_cast<u32>(mListOffsetAndNum) & 0xFFFFu); }
    u32 getObjectsOffset() const { return 4u * (static_cast<u32>(mObjOffsetAndNum) & 0xFFFFu); }
    u32 getNumLists() const { return static_cast<u32>(mListOffsetAndNum) >> 16; }
    s32 getNumObjects() const { return static_cast<s32>(static_cast<u32>(mObjOffsetAndNum) >> 16); }

    be<u32> mNameHash;
    be<u32> mListOffsetAndNum;
    be<u32> mObjOffsetAndNum;
};
BOTW_CHECK_SIZE(ResParameterListData, 0x0c);
BOTW_CHECK_OFFSET(ResParameterListData, mNameHash, 0x00);
BOTW_CHECK_OFFSET(ResParameterListData, mListOffsetAndNum, 0x04);
BOTW_CHECK_OFFSET(ResParameterListData, mObjOffsetAndNum, 0x08);

struct ResParameterList {
    ResParameterList() : mPtr(nullptr) {}
    explicit ResParameterList(ResParameterListData* p) : mPtr(p) {}

    ResParameterListData* ptr() const { return mPtr; }
    u32 getParameterListNameHash() const { return ptr()->getParameterListNameHash(); }

    gptr<ResParameterListData> mPtr;
};
BOTW_CHECK_SIZE(ResParameterList, 0x04);

} // namespace agl::utl
