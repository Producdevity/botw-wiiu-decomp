#include "botw/heap_manager.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0361ccdc(void* storage);

extern "C" const unsigned char data_102fc2a8[];

extern "C" void* data_1047b418;

extern "C" Disposer* data_1047b41c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102fc2a8;
    }
};
} // namespace

extern "C" void* fn_0361cda8(void* heap) {
    if (data_1047b418 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x300, heap, 4));
        data_1047b41c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0361ccdc(instance);
        }
        data_1047b418 = instance;
    }
    return data_1047b418;
}

extern "C" void fn_0361d384(void*, void*) {}

extern "C" void fn_0361db54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0361db68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0361dc3c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0361dd10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0361dea8(void*, void*) {}

extern "C" void fn_0361deac(void*) {}

extern "C" unsigned data_10558654;

extern "C" float data_10558658;

extern "C" float data_1055865c;

extern "C" unsigned data_10558660;

extern "C" const float data_102fc40c;

extern "C" const float data_102fc410;

extern "C" void fn_0361dfbc() {
    data_10558654 = 0;
    data_10558658 = data_102fc40c;
    data_1055865c = data_102fc410;
    data_10558660 = 0x8004efu;
}
