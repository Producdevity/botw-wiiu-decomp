#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/heap_manager.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035fd220(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035fd2f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035fd3c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_035fd3dc(void* storage);

extern "C" const unsigned char data_102f79f8[];

extern "C" void* data_1047b054;

extern "C" Disposer* data_1047b058;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102f79f8;
    }
};
} // namespace

extern "C" void* fn_035fd518(void* heap) {
    if (data_1047b054 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x80, heap, 4));
        data_1047b058 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_035fd3dc(instance);
        }
        data_1047b054 = instance;
    }
    return data_1047b054;
}

extern "C" void fn_035fd5b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" int fn_035fd628(void*);

namespace {
struct Other {
    unsigned char unknown_0[0x43C];
    s32 value;
};

struct ValueFallbackTarget {
    unsigned char unknown_0[0x6C];
    s32 value;
};
} // namespace

extern "C" s32 fn_035ff1f8(void* object) {
    Other* other = (Other*)fn_035fd628(object);
    if (other != 0) {
        return other->value;
    }
    return static_cast<ValueFallbackTarget*>(object)->value;
}

extern "C" int fn_035ff6a8() { return 0; }
