// Adapted from open-ead/agl (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "utility/aglParameter.h"

namespace agl::utl {

static constexpr u32 kIParameterListCtor = 0x03ad417cu;
static constexpr u32 kIParameterListAddList = 0x03ad41f4u;
static constexpr u32 kIParameterListAddObj = 0x03ad425cu;

class IParameterList {
  public:
    struct NoInitTag {};

    IParameterList() {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kIParameterListCtor, this);
#endif
    }

    explicit IParameterList(NoInitTag) {}

    void addList(IParameterList* child, const sead::SafeString& name);
    void addObj(IParameterObj* child, const sead::SafeString& name);
    void clearList();
    void clearObj();
    void removeList(IParameterList* child);
    void removeObj(IParameterObj* child);
    ResParameterObjData* searchResParameterObj_(const ResParameterList* res,
                                                const IParameterObj& obj) const;
    IParameterList* searchChildParameterList_(const ResParameterList* res) const;
    ResParameterListData* searchResParameterList_(const ResParameterList* res,
                                                  const IParameterList& list) const;
    void applyResParameterObjB_(bool interpolate, const ResParameterList* res, f32 t);
    void applyResParameterListB_(bool interpolate, const ResParameterList* res, f32 t);
    void applyResParameterList(const ResParameterList* list);

    // Each field sits in its own anonymous union so that constructing the object never writes to
    // guest memory: the guest constructors initialize these fields.
    union {
        gptr<IParameterObj> mpChildObjHead;
    };
    union {
        gptr<IParameterObj> mpChildObjTail;
    };
    union {
        gptr<IParameterList> mpChildListHead;
    };
    union {
        gptr<IParameterList> mpChildListTail;
    };
    union {
        be<u32> mNameHash;
    };
    union {
        gptr<IParameterList> mNext;
    };
    union {
        gptr<IParameterList> mParent;
    };
    union {
        gptr<const char> mName;
    };
#if BOTW_GUEST_LAYOUT
    union {
        gptr<const void> mVtable;
    };
#endif
};
BOTW_CHECK_SIZE(IParameterList, 0x24);

class ParameterList : public IParameterList {
  public:
    using IParameterList::IParameterList;
};
BOTW_CHECK_SIZE(ParameterList, 0x24);

} // namespace agl::utl
