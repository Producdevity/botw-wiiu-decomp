#include "botw/heap_manager.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02e26364(void* storage) {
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

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02e264f4(void* storage);

extern "C" const unsigned char data_10212c94[];

extern "C" void* data_10467bd8;

extern "C" Disposer* data_10467bdc;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10212c94;
    }
};
} // namespace

extern "C" void* fn_02e26c2c(void* heap) {
    if (data_10467bd8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1040, heap, 4));
        data_10467bdc = new (memory + 12) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02e264f4(instance);
        }
        data_10467bd8 = instance;
    }
    return data_10467bd8;
}

namespace {
struct InferredObject {
    unsigned char padding_0[316];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_02e26ccc(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_0378da14(void*);

extern "C" void fn_02e26dc0(void* object) {
    *(int*)object = -1;
    fn_0378da14((char*)object + 4);
}

extern "C" void fn_02e28b54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02e28bb8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02e28c8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02e28d60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02e28d78(void* storage) {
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
