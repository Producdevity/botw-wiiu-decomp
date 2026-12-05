#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"

extern "C" void* fn_033e5734(void* p) { return (char*)p + 276; }

extern "C" void fn_033e9778(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033e978c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033e9860(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033e9934(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033e9948(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033e995c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033e9a30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033e9b04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033e9cfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033e9d10(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033e9de4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033e9eb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033e9fb4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033ea088(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_033ea110(void* storage) {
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

extern "C" char* fn_033ea150(void* object) { return (char*)object; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_033ec4e8(void* storage);

extern "C" const unsigned char data_102be968[];

extern "C" void* data_1046f37c;

extern "C" Disposer* data_1046f380;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102be968;
    }
};
} // namespace

extern "C" void* fn_033ec5bc(void* heap) {
    if (data_1046f37c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x40, heap, 4));
        data_1046f380 = new (memory + 16) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_033ec4e8(instance);
        }
        data_1046f37c = instance;
    }
    return data_1046f37c;
}

extern "C" char* data_1047dc04;

extern "C" void fn_033ec714(int value) { *(int*)(data_1047dc04 + 64) = value + 4; }

extern "C" void fn_033ec8c8(int, void*, int, int);

namespace {
struct Node {
    char padding_0[116];
    char* vtable;
};
} // namespace

extern "C" void fn_033ecac0(int sourceId, void* node, int mode) {
    int index;
    int count;

    index = 0;
    count = (*(int (**)(void*))(((Node*)node)->vtable + 188))(node);
    if (count > 0) {
        do {
            fn_033ec8c8(sourceId, node, index, mode);
            count -= 1;
            index += 1;
        } while (count != 0);
    }
}

extern "C" void fn_033ecbac(int, void*, int, int);

extern "C" void fn_033ecc68(int sourceId, void* node, int mode) {
    int index;
    int count;

    index = 0;
    count = (*(int (**)(void*))(((Node*)node)->vtable + 188))(node);
    if (count > 0) {
        do {
            fn_033ecbac(sourceId, node, index, mode);
            count -= 1;
            index += 1;
        } while (count != 0);
    }
}

extern "C" void fn_033ec7ac(int, void*, int, int, int);

extern "C" void fn_033ecd54(int sourceId, void* node, int mode) {
    int index;
    int count;

    index = 0;
    count = (*(int (**)(void*))(((Node*)node)->vtable + 188))(node);
    if (count > 0) {
        do {
            fn_033ec7ac(sourceId, node, index, mode, 0);
            count -= 1;
            index += 1;
        } while (count != 0);
    }
}

extern "C" int fn_033ef238(int value, void* object) {
    return ((*(unsigned short*)((char*)object + 20)) >> 1) & 1;
}
