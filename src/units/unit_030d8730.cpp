#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_030cb634(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void* fn_030cbe50(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_030b94c0(void*, int);

extern "C" void fn_030d1500(void* object, int count) {
    int remaining = count;
    if (remaining > 0) {
        do {
            fn_030b94c0(object, 9);
            remaining -= 1;
        } while (remaining != 0);
    }
}

struct Opaque_030d2488 {
    void* target;
};

extern "C" void fn_030d5274(void* target);

extern "C" void fn_030d2488(Opaque_030d2488* handle) {
    if (handle->target)
        fn_030d5274(handle->target);
}

extern "C" bool fn_030d24b4(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" unsigned fn_030d259c(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" int fn_030d25a4(BufferedSafeString* self, const SafeString* source, int copyLength) {
    char* destination = self->string;
    const char* text = safe_string_cstr(source);
    if (destination == text)
        return 0;
    if (copyLength < 0)
        copyLength = safe_string_length(source);
    int size = self->size;
    if (copyLength >= size)
        copyLength = size - 1;
    fn_0434bff8((int)destination, (int)text, copyLength, 0);
    destination[copyLength] = data_10263a00[0];
    return copyLength;
}

extern "C" void fn_030d2ae4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d2af8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030d2bcc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d2ca0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d2d9c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d2e70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030d35d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030d35e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d3864(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030d3938(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d3a0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d3a20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030d3af4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d3bc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030d6cc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d6cd8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d6dac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d6ea8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d6f7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d6f90(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030d7064(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d7138(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030d714c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030d7220(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void fn_0308ee5c(void*, void*);

extern "C" void* fn_030d3cc4();

namespace {
struct Owner {
    char unknown_0[132];
    void* heap;
};
} // namespace

extern "C" void* fn_030d7234(void* owner, void* heap) {
    if (heap == 0) {
        heap = ((Owner*)owner)->heap;
    }
    void* storage = fn_0308e5a0(0x8CU, heap, 4);
    void* created = storage;
    if (storage != 0) {
        created = fn_030d3cc4();
    }
    fn_0308ee5c(owner, created);
    return created;
}

extern "C" void fn_0308eee4(int, int);

extern "C" void* fn_030d72a0(void* owner, void* heap) {
    if (heap == 0) {
        heap = ((Owner*)owner)->heap;
    }
    void* storage = fn_0308e5a0(0x8CU, heap, 4);
    void* created = storage;
    if (storage != 0) {
        created = fn_030d3cc4();
    }
    fn_0308eee4((int)(owner), (int)(created));
    return created;
}

extern "C" void fn_04348e60(int);

extern "C" void fn_030d733c(int value, int index) { fn_04348e60(index); }

extern "C" void fn_04348be0(int);

extern "C" void fn_030d7cc0(void* object) { fn_04348be0(*(int*)((char*)object + 96)); }

extern "C" void fn_04348c18(int);

extern "C" void fn_030d7d04(void* object) { fn_04348c18(*(int*)((char*)object + 40)); }

typedef signed char s8;

typedef int s32;

extern "C" int fn_030d730c(void*);

extern "C" void fn_030d733c(int, int);

namespace {
struct ModeStoreTarget {
    unsigned char unknown_0[0x79];
    s8 mode;
};
} // namespace

extern "C" void fn_030d7ed8(void* self) {
    s32 mode = fn_030d730c(self);
    fn_030d733c((s32)self, mode);
    static_cast<ModeStoreTarget*>(self)->mode = static_cast<s8>(mode);
}
