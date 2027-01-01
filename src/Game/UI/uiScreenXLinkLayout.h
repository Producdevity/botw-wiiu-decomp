#pragma once

#include "Game/UI/uiScreenXLinkController.h"
#include "prim/seadSafeString.h"

namespace uking::ui {

struct ScreenHeap {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> vtable;

    template <typename T> T* allocate(u32 count) {
        const u32 target = vtable[0x34 / sizeof(u32)];
        return botw::abi::call<T*>(target, this, count * static_cast<u32>(sizeof(T)), 4);
    }

    void allocateString(sead::BufferedSafeString& name, s32 capacity) {
        name.mStringTop = allocate<char>(capacity);
        name.mBufferSize = capacity;
#if BOTW_GUEST_LAYOUT
        name.mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
        name.assureTerminationImpl_();
    }
};
BOTW_CHECK_SIZE(ScreenHeap, 0x10);

struct LayoutPane {
    gptr<LayoutPane> next;
    BOTW_PAD(0x04, 4);
    gptr<const be<u32>> vtable;
    BOTW_PAD(0x0c, 8);
    gptr<LayoutPane> firstChild;
    BOTW_PAD(0x18, 0x68);
    char name[0x20];
    BOTW_PAD(0xa0, 0x0c);
    gptr<ScreenLayout> parts;
};
BOTW_CHECK_SIZE(LayoutPane, 0xb0);
BOTW_CHECK_OFFSET(LayoutPane, firstChild, 0x14);
BOTW_CHECK_OFFSET(LayoutPane, name, 0x80);
BOTW_CHECK_OFFSET(LayoutPane, parts, 0xac);

struct ScreenLayout {
    BOTW_PAD(0x00, 0x0c);
    gptr<LayoutPane> rootPane;
    BOTW_PAD(0x10, 0x40);
    gptr<void> parent;
};
BOTW_CHECK_SIZE(ScreenLayout, 0x54);
BOTW_CHECK_OFFSET(ScreenLayout, rootPane, 0x0c);
BOTW_CHECK_OFFSET(ScreenLayout, parent, 0x50);

struct ScreenLayoutVisitor {
    gptr<ScreenLayout> layouts[6];
    be<u32> currentPane;
    gptr<ScreenHeap> heap;
    gptr<sead::Buffer<ScreenPane>> panes;

    const char* rootName(u32 depth) const { return layouts[depth]->rootPane->name; }
};
BOTW_CHECK_SIZE(ScreenLayoutVisitor, 0x24);
BOTW_CHECK_OFFSET(ScreenLayoutVisitor, currentPane, 0x18);
BOTW_CHECK_OFFSET(ScreenLayoutVisitor, panes, 0x20);

u32 collectPanes(LayoutPane* pane, u32 depth, ScreenLayoutVisitor* visitor);
u32 gatherAnimations(sead::Buffer<ScreenAnimation>* animations,
                     const sead::Buffer<ScreenPane>* panes, ScreenHeap* heap);

} // namespace uking::ui
