#include "botw/teardown.h"

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_031fdbb4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

typedef unsigned int u32;

extern "C" void fn_03414bf8(void);

extern "C" void fn_03414fe8(void);

extern "C" void fn_03415c6c(void);

extern "C" void* data_1046ca64;

extern "C" void fn_031fdc08(void) {
    fn_03415c6c();
    fn_03414fe8();
    if (((void*)data_1046ca64 == 0) ||
        (((u32)(*(u32*)((char*)(data_1046ca64) + (0x18))) >> 0x1EU) & 1)) {
        fn_03414bf8();
    }
}

extern "C" void fn_031fdc4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fdcc0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_03414c80(void);

extern "C" void fn_03414d14(void);

extern "C" void fn_031fdd14(void) {
    if (((void*)data_1046ca64 != 0) &&
        !(((u32)(*(u32*)((char*)(data_1046ca64) + (0x18))) >> 0x1EU) & 1)) {
        fn_03414bf8();
        fn_03414c80();
    }
    fn_03414d14();
}

extern "C" void fn_031fdd58(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fdde0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fde40(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fdea0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe008(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe0b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe108(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe664(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe6bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe7b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031fe81c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}
