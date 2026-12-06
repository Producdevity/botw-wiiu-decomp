#include "botw/fast_mutex_section.h"

struct ListNode {
    ListNode* next;
};

extern "C" void fn_0420ce6c(ListNode* node);

extern "C" unsigned data_10492390;

extern "C" FastMutexSection data_10492394;

extern "C" ListNode data_1046c8b8;

extern "C" FastMutexSection* fn_030ac724() {
    if (!data_10492390) {
        data_10492390 = 1;
        fn_030bb49c(&data_10492394);
        fn_0420ce6c(&data_1046c8b8);
    }
    return &data_10492394;
}

extern "C" unsigned data_1049240c;

extern "C" FastMutexSection data_104923d0;

extern "C" ListNode data_1046c8c4;

extern "C" FastMutexSection* fn_030ac77c() {
    if (!data_1049240c) {
        data_1049240c = 1;
        fn_030bb49c(&data_104923d0);
        fn_0420ce6c(&data_1046c8c4);
    }
    return &data_104923d0;
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0308e6d4(void*);

namespace {
struct ChildReleaseTarget {
    char unknown_0[0x1C];
    void* child;
};
} // namespace

extern "C" void fn_030ac96c(void* object, s32 flags) {
    if (object != 0) {
        void* child = static_cast<ChildReleaseTarget*>(object)->child;
        if (child != 0) {
            fn_0308e6d4(child);
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct Manager {
    char unknown_0[0x20];
    unsigned char active;
};
} // namespace

extern "C" void fn_030ac9c4(void);

extern "C" void fn_030adb68(void*);

extern "C" void* data_1046c8e8;

extern "C" void fn_030adc50(void) {
    Manager* manager = (Manager*)data_1046c8e8;
    if (manager != 0 && manager->active != 0) {
        fn_030adb68(data_1046c8e8);
        return;
    }
    fn_030ac9c4();
}

extern "C" void fn_030acb24(void);

extern "C" void fn_030adb8c(void*);

extern "C" void* data_1046c8e8;

extern "C" void fn_030adca0(void) {
    Manager* manager = (Manager*)data_1046c8e8;
    if (manager != 0 && manager->active != 0) {
        fn_030adb8c(data_1046c8e8);
        return;
    }
    fn_030acb24();
}
