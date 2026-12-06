extern "C" void fn_0434bff8(int, int, int, int);

extern "C" void fn_03f91d20(int value, int index, int count) {
    if (((unsigned)value) != index)
        fn_0434bff8(value, index, count, 0);
}

extern "C" void* fn_0434c000(void* dst, int value, unsigned size);

extern "C" void* fn_03f91d30(void* object, int value, int index) {
    return fn_0434c000(object, value & 0xff, index);
}

extern "C" void fn_03f91d38(int value, int index, int count) {
    if (((unsigned)value) != index)
        fn_0434bff8(value, index, count, 0);
}

extern "C" void fn_03f91d48(int value, int index, int count) {
    if (((unsigned)value) != index)
        fn_0434bff8(value, index, count, 0);
}

extern "C" void fn_03f91d58(void*, int) {}

extern "C" int data_1047ff84;

extern "C" void fn_03f92134(int value) { data_1047ff84 = value; }

extern "C" int fn_03f922c0(int value, void* object) { return *(int*)((char*)object + -12); }

struct ThreadAllocator {
    void* const* vtable;
};

struct ThreadAllocatorContext {
    unsigned char unknown_0[0x2c];
    ThreadAllocator* allocator;
};

typedef void* (*ThreadAllocateFn)(ThreadAllocator* allocator, unsigned size);

extern "C" unsigned char data_1045cc14[];

extern "C" ThreadAllocatorContext** fn_0434d168(void* index);

extern "C" void* fn_03f922f0(unsigned size) {
    ThreadAllocator* allocator = (*fn_0434d168(data_1045cc14))->allocator;
    return reinterpret_cast<ThreadAllocateFn>(allocator->vtable[5])(allocator, size);
}

typedef int s32;

namespace {
struct Allocator {
    void* const* vtable;
};

struct Context {
    unsigned char unknown_0[0x2C];
    Allocator* allocator;
};
} // namespace

struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" void fn_03f92340(s32 address, s32 size) {
    Context* context = (Context*)*fn_0434d168(data_1045cc14);
    Allocator* allocator = context->allocator;
    ((s32 (*)(Allocator*, s32, s32))allocator->vtable[7])(allocator, address, size);
}

extern "C" int data_105bb490;

extern "C" void fn_03f923a0(int value) { data_105bb490 = value; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03f923b8(void* self, int first, int second) {
    if (self != 0 || (self = fn_0308e578(8)) != 0) {
        *(int*)((char*)self + 0) = first;
        *(int*)((char*)self + 4) = second;
    }
}

extern "C" unsigned fn_03f947d0(void* p) { return *(unsigned*)((char*)p + 8); }
