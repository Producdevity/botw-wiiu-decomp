extern "C" void fn_03626c24(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

typedef signed char s8;

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_030de9e8(void*, void*, void*, void*);

extern "C" s32 data_102fd2b4;

namespace {
struct KindCounterInitTarget {
    s8 kind;
    char unknown_1[3];
    s32 counter;
    char member[0x34];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03626e60(void* memory, void* first, void* second, s8 kind) {
    KindCounterInitTarget* object = static_cast<KindCounterInitTarget*>(memory);

    if ((object != 0) ||
        (object = static_cast<KindCounterInitTarget*>(fn_0308e578(0x40U)), ((object == 0) == 0))) {
        object->kind = kind;
        s32* counter = &object->counter;
        object->vtable = &data_102fd2b4;
        if ((counter != 0) || (counter = (s32*)(fn_0308e578(4U)), ((counter == 0) == 0))) {
            *counter = 0;
        }
        fn_030de9e8(object->member, first, second, (void*)kind);
    }
    return object;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030dea80(void*, unsigned);

extern "C" void fn_03626f08(void* object, s32 flags) {
    if (object != 0) {
        fn_030dea80((char*)object + 8, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned fn_03627350(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" int fn_036279a8(void* object) { return ((*(int*)((char*)object + 20)) - 1) & 0xff; }
