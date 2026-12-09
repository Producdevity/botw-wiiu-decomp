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

    void addList(IParameterList* child, const sead::SafeString& name) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kIParameterListAddList, this, child, &name);
#else
        (void)child;
        (void)name;
#endif
    }

    void addObj(IParameterObj* child, const sead::SafeString& name) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kIParameterListAddObj, this, child, &name);
#else
        (void)child;
        (void)name;
#endif
    }

    union {
        struct {
            gptr<IParameterObj> mpChildObjHead;
            gptr<IParameterObj> mpChildObjTail;
            gptr<IParameterList> mpChildListHead;
            gptr<IParameterList> mpChildListTail;
            be<u32> mNameHash;
            gptr<IParameterList> mNext;
            gptr<IParameterList> mParent;
            gptr<const char> mName;
#if BOTW_GUEST_LAYOUT
            gptr<const void> mVtable;
#endif
        };
    };
};
BOTW_CHECK_SIZE(IParameterList, 0x24);

class ParameterList : public IParameterList {
  public:
    using IParameterList::IParameterList;
};
BOTW_CHECK_SIZE(ParameterList, 0x24);

} // namespace agl::utl
