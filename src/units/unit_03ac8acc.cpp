#include "botw/heap_manager.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03ac2994(void* storage);

extern "C" const unsigned char data_1036a248[];

extern "C" void* data_1047eb9c;

extern "C" Disposer* data_1047eba0;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1036a248;
    }
};
} // namespace

extern "C" void* fn_03ac2adc(void* heap) {
    if (data_1047eb9c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1a0, heap, 4));
        data_1047eba0 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03ac2994(instance);
        }
        data_1047eb9c = instance;
    }
    return data_1047eb9c;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03ac50a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ac5178(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ac52d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ac52ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ac53c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ac5494(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ac5958(void*, void*);

extern "C" void fn_03ac5978(void*);

namespace {
struct Owner {
    char unknown_0[0x360];
    void* resource;
    char unknown_364[0x684 - 0x364];
    char pool[1];
};
} // namespace

extern "C" void fn_03ac8b44(void* owner) {
    Owner* self = (Owner*)owner;
    void* resource = self->resource;

    if (resource != 0) {
        fn_03ac5958(self->pool, resource);
        self->resource = 0;
    }
    fn_03ac5978(self->pool);
}
