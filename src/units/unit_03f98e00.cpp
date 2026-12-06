struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator;
struct AllocatorVtable {
    unsigned char unknown_0[0x14];
    void* (*allocate)(Allocator*, int size);
};
struct Allocator {
    AllocatorVtable* vtable;
};
struct ThreadAllocatorContext_ {
    unsigned char unknown_0[0x2C];
    Allocator* allocator;
};
inline void* allocateFromThread(int size) {
    Allocator* allocator =
        reinterpret_cast<ThreadAllocatorContext_*>(*fn_0434d168(data_1045cc14))->allocator;
    return allocator->vtable->allocate(allocator, size);
}
} // namespace

extern "C" int data_103fe9ec;

extern "C" void fn_03f99d2c(int** memory) {
    int** object = memory;
    if (object == 0) {
        object = (int**)allocateFromThread(4);
    }
    if (object != 0) {
        *object = &data_103fe9ec;
    }
}

extern "C" int fn_03f99e08() { return 0; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" void fn_03f99e40(int value, int index, int count) {
    if (((unsigned)value) != index)
        fn_0434bff8(value, index, count, 0);
}

extern "C" void fn_0420cf8c(int);

extern "C" void fn_03f9a018(int value) { fn_0420cf8c(value); }

// Observed behavior: count bytes before a zero terminator using pointer difference. Original types
// and names are unknown.
extern "C" unsigned fn_03f9a194(const char* text) {
    const char* end = text;
    while (*end)
        ++end;
    return end - text;
}

extern "C" void fn_03f9a2f8(int value, int index, int count) {
    if (((unsigned)value) != index)
        fn_0434bff8(value, index, count, 0);
}

extern "C" void* fn_0434c000(void* dst, int value, unsigned size);

extern "C" void* fn_03f9a308(void* object, int value, int index) {
    return fn_0434c000(object, value & 0xff, index);
}

extern "C" void fn_03f9c0b0(int* memory) {
    int* object = memory;
    if (object == 0) {
        object = (int*)allocateFromThread(4);
    }
    if (object != 0) {
        *object = 0;
    }
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03f9f648(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}
