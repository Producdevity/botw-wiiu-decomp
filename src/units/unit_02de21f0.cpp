#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"

extern "C" void fn_02de1bd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_101ee248[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030a5ab4(void* object, unsigned flags);

extern "C" void fn_03619dcc(void*, int);

extern "C" void fn_02de1be4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_101ee248;
            (*(const void**)((char*)object + 1424)) = table;
        }
        fn_030a5ab4((char*)object + 1412, 0);
        fn_03619dcc(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02de1e20(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02de1ef4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02de1fc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02de1fdc(int a0, int a1) {}

extern "C" bool fn_02de1fe0(void* p) { return true; }

extern "C" int fn_02de1fe8() { return 0; }

extern "C" void fn_02de2068(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int data_104640c8;

extern "C" void fn_02de21e4(int value) { data_104640c8 = value; }

extern "C" void fn_02de22c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02de22d8(void* storage);

extern "C" const unsigned char data_101ee32c[];

extern "C" void* data_104640d0;

extern "C" Disposer* data_104640d4;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101ee32c;
    }
};
} // namespace

extern "C" void* fn_02de23c4(void* heap) {
    if (data_104640d0 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x254, heap, 4));
        data_104640d4 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02de22d8(instance);
        }
        data_104640d0 = instance;
    }
    return data_104640d0;
}
