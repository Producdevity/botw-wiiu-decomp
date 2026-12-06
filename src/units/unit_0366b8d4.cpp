extern "C" unsigned char data_1047be44[];

extern "C" void* fn_036648d4() { return data_1047be44; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03670f78(void*, void*);

extern "C" s32 data_1030227c;

namespace {
struct Layout {
    char unknown_0[0xC];
    s32* vtable;
};
} // namespace

extern "C" void fn_036650a4(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1030227c;
        fn_03670f78(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03666158(void*);

extern "C" void fn_036661d0(void*);

namespace {
struct Manager {
    unsigned char unknown_0[0x530];
    s32 state;
};
} // namespace

extern "C" Manager* data_1047be88;

extern "C" void fn_036662ec(void* object) {
    if (data_1047be88->state != 3) {
        fn_03666158(object);
        fn_036661d0(object);
    }
}

namespace {
struct CountDecrementTarget {
    unsigned char unknown_0[0x370];
    int count;
};
} // namespace

extern "C" void fn_03669d7c(void* owner) {
    CountDecrementTarget* object = static_cast<CountDecrementTarget*>(owner);
    if (object->count != 0) {
        object->count--;
    }
}

extern "C" unsigned char fn_0366ad14(void* p) { return *((unsigned char*)p + 24); }

extern "C" void fn_0366b6c8(void* p) { *(int*)((char*)p + 864) = 4; }

extern "C" void fn_0366b6d4(void* p) { *(int*)((char*)p + 868) = 4; }

extern "C" unsigned char fn_0366b8cc(void* p) { return *((unsigned char*)p + 896); }
