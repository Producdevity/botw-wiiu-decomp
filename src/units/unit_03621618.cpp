#include "botw/teardown.h"
#include "botw/heap_manager.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0361e81c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0361e914(void* storage);

extern "C" const unsigned char data_102fc744[];

extern "C" void* data_1047b43c;

extern "C" Disposer* data_1047b440;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102fc744;
    }
};
} // namespace

extern "C" void* fn_0361ea44(void* heap) {
    if (data_1047b43c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x128, heap, 4));
        data_1047b440 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0361e914(instance);
        }
        data_1047b43c = instance;
    }
    return data_1047b43c;
}

typedef unsigned char u8;

extern "C" void fn_0361eae4(void*, void*);

namespace {
struct CursorAdvanceTarget {
    char unknown_0[0x14];
    u8 active;
    char unknown_15[3];
    char* cursor;
};
} // namespace

extern "C" void fn_0361eba4(void* object) {
    if (static_cast<CursorAdvanceTarget*>(object)->active != 0) {
        fn_0361eae4(object, static_cast<CursorAdvanceTarget*>(object)->cursor);
        static_cast<CursorAdvanceTarget*>(object)->cursor =
            static_cast<CursorAdvanceTarget*>(object)->cursor + 1;
    }
}

extern "C" void fn_0361f060(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0361f088(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0361f15c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0361f230(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0361f3cc(void* p) { *(int*)((char*)p + 24) = 8; }

extern "C" void fn_0361f45c(void* p) { *((unsigned char*)p + 78) = 8; }

extern "C" bool fn_0361f948(void* p) { return *(int*)((char*)p + 24) >= 8; }

extern "C" void fn_0361faa0(int, int, int);

extern "C" void fn_0361fdd8(int value, int index) { fn_0361faa0(value, index, 1); }

extern "C" void fn_0361fe1c(void* p, unsigned v) { *(unsigned*)((char*)p + 32) = v; }
