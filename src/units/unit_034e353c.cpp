#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"

extern "C" void fn_034e054c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034e0560(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034e0574(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034e0648(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034e071c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034e0804(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_034e0928(void* storage);

extern "C" const unsigned char data_102ceb2c[];

extern "C" void* data_1046ff38;

extern "C" Disposer* data_1046ff3c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102ceb2c;
    }
};
} // namespace

extern "C" void* fn_034e0ab0(void* heap) {
    if (data_1046ff38 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xa0, heap, 4));
        data_1046ff3c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_034e0928(instance);
        }
        data_1046ff38 = instance;
    }
    return data_1046ff38;
}

extern "C" void fn_034e1194(void* p) { *((unsigned char*)p + 72) = 1; }

extern "C" void fn_034e1194(void*);

namespace {
struct LowFlagGate {
    char unknown_0[0x94];
    unsigned short flags;
};
} // namespace

extern "C" int fn_034e11a0(void* object) {
    unsigned int flags = static_cast<LowFlagGate*>(object)->flags;
    flags &= 1;
    if (flags) {
        fn_034e1194(object);
        return 2;
    }
    return 5;
}

typedef int s32;

extern "C" s32 data_10555430;

extern "C" s32 fn_034e11e4(void) {
    void* const* vt1;
    ((s32 (*)(s32*))(vt1 = *(void* const**)((char*)(&data_10555430) + (4)))[7])(&data_10555430);
    return (*(s32*)((char*)(&data_10555430) + (0)));
}

extern "C" void fn_034e2da8(void* p) { *((unsigned char*)p + 70) = 1; }
