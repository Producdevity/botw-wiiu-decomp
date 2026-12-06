#include "botw/teardown.h"
#include "botw/heap_manager.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03430d30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03430d44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03430d58(void* storage);

extern "C" const unsigned char data_102c67e8[];

extern "C" void* data_1046f694;

extern "C" Disposer* data_1046f698;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102c67e8;
    }
};
} // namespace

extern "C" void* fn_03430dc8(void* heap) {
    if (data_1046f694 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x8c, heap, 4));
        data_1046f698 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03430d58(instance);
        }
        data_1046f694 = instance;
    }
    return data_1046f694;
}

typedef signed char s8;

extern "C" void fn_03430f34(void*, void*);

extern "C" void fn_03431054(void*, void*);

namespace {
struct FlagClearTarget {
    char unknown_0[0x19];
    s8 flag_19;
};
} // namespace

extern "C" void fn_03431174(void* object, void* arg) {
    fn_03430f34(object, arg);
    fn_03431054(object, arg);
    static_cast<FlagClearTarget*>(object)->flag_19 = 0;
}

extern "C" void fn_03434e6c(void*, void*, void*);

extern "C" void fn_0343513c(void*, void*, void*);

extern "C" void fn_03435608(void*, void*, void*);

extern "C" void fn_034359e8(void*, void*, void*);

extern "C" void fn_03435ad4(void*, void*, void*);

extern "C" void fn_03435be0(void*, void*, void*);

extern "C" void fn_03435d80(void*, void*, void*);

extern "C" void fn_03435e88(void*, void*, void*);

extern "C" void fn_03435f4c(void* a, void* b, void* c) {
    fn_03434e6c(a, b, c);
    fn_0343513c(a, b, c);
    fn_03435608(a, b, c);
    fn_034359e8(a, b, c);
    fn_03435ad4(a, b, c);
    fn_03435be0(a, b, c);
    fn_03435d80(a, b, c);
    fn_03435e88(a, b, c);
}

extern "C" void fn_0343e184() {}

extern "C" void fn_0343edf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0343ee0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0343eee0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0343f340(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0343f354(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0343f4d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0343f65c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0343f670(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
