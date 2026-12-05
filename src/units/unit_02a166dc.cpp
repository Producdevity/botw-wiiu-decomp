#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"

extern "C" void fn_02a148c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02a148d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02a148ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02a149c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_02a14aa8(void* storage);

extern "C" const unsigned char data_10187490[];

extern "C" void* data_10463708;

extern "C" Disposer* data_1046370c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10187490;
    }
};
} // namespace

extern "C" void* fn_02a14db8(void* heap) {
    if (data_10463708 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x304, heap, 4));
        data_1046370c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02a14aa8(instance);
        }
        data_10463708 = instance;
    }
    return data_10463708;
}

extern "C" int fn_0310d944(void*, void*);

extern "C" void* data_1046ca84;

extern "C" int fn_02a14ee0(void* self) {
    void* owner = data_1046ca84;
    if (owner == 0) {
        return 0;
    }
    int offset = 0x1C;
    char* vtable = *(char**)((char*)self + 4);
    (*(void (**)(void*))(vtable + offset))(self);
    void** field = (void**)self;
    return fn_0310d944(owner, *field) != 0;
}
