struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator;
struct AllocatorVtable {
    unsigned char padding_0[0x14];
    void* (*allocate)(Allocator*, int size);
};
struct Allocator {
    AllocatorVtable* vtable;
};
struct ThreadAllocatorContext_ {
    unsigned char padding_0[0x2C];
    Allocator* allocator;
};
inline void* allocateFromThread(int size) {
    Allocator* allocator =
        reinterpret_cast<ThreadAllocatorContext_*>(*fn_0434d168(data_1045cc14))->allocator;
    return allocator->vtable->allocate(allocator, size);
}
} // namespace

extern "C" void fn_0417246c(int* memory) {
    int* object = memory;
    if (object == 0) {
        object = (int*)allocateFromThread(4);
    }
    if (object != 0) {
        *object = 2;
    }
}

extern "C" void fn_04174190(__vec2x32float__* output, const __vec2x32float__* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
    output[4] = input[4];
    output[5] = input[5];
}

extern "C" unsigned fn_041743a8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_041743b0(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_041743b8(void* p, int i) { return *(char**)((char*)p + 0) + i * 64; }
