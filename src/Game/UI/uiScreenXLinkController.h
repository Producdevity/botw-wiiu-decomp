#pragma once

#include "container/seadBuffer.h"

namespace uking::ui {

struct LayoutPane;
struct ScreenLayout;

struct ScreenPane {
    gptr<LayoutPane> pane;
    gptr<ScreenLayout> layout;
    gptr<const char> name;

    void clear() {
        layout = nullptr;
        pane = nullptr;
        name = nullptr;
    }
};
BOTW_CHECK_SIZE(ScreenPane, 0x0c);

struct ScreenAnimation {
    gptr<void> animation;
    gptr<const char> name;
    u8 active;
    BOTW_PAD(0x09, 3);

    void clear() {
        name = nullptr;
        animation = nullptr;
        active = 0;
    }
};
BOTW_CHECK_SIZE(ScreenAnimation, 0x0c);

struct ScreenUser {
    BOTW_PAD(0x00, 0x6e);
    u8 layoutFlag;
};
BOTW_CHECK_OFFSET(ScreenUser, layoutFlag, 0x6e);

struct ScreenControllerInterface {
    gptr<const void> vtable;
    gptr<ScreenUser> user;
};
BOTW_CHECK_SIZE(ScreenControllerInterface, 0x08);
BOTW_CHECK_OFFSET(ScreenControllerInterface, user, 0x04);

struct ScreenController {
    gptr<const void> vtable;
    ScreenControllerInterface interface;
    sead::Buffer<ScreenPane> panes;
    sead::Buffer<ScreenAnimation> animations;
    be<u16> animationCount;

    const char* getPaneName(u32 index) const;
    const char* getAnimationName(u32 index) const;
};
BOTW_CHECK_SIZE(ScreenController, 0x20);
BOTW_CHECK_OFFSET(ScreenController, interface, 0x04);
BOTW_CHECK_OFFSET(ScreenController, panes, 0x0c);
BOTW_CHECK_OFFSET(ScreenController, animations, 0x14);
BOTW_CHECK_OFFSET(ScreenController, animationCount, 0x1c);

} // namespace uking::ui
