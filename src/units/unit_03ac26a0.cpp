#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/heap_manager.h"

extern "C" void fn_03ab50b4(void*) {}

extern "C" void fn_03ab52f0(void*) {}

extern "C" void fn_03ab52f4(void*, void*) {}

extern "C" void fn_03ab6898(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ab68ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ab68c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ab68d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03ab6c50(void* p) { return true; }

extern "C" void fn_03ab8394(void*) {}

extern "C" void fn_03ab85d8(void*) {}

namespace {
struct Owner {
    unsigned char unknown_0[0x4A4];
    void* buffer;
};
} // namespace

extern "C" void fn_03ac4e2c(void*, void*);

extern "C" void* data_1047eb9c;

extern "C" void fn_03ab9390(void* object) {
    Owner* owner = (Owner*)object;
    void* buffer = owner->buffer;
    if (buffer != 0) {
        fn_03ac4e2c(data_1047eb9c, buffer);
    }
    ((Owner*)object)->buffer = 0;
}

extern "C" void fn_03aba7c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aba7ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aba800(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aba89c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aba9f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03abaa04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03abaad8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03abac8c(void* p) { return true; }

extern "C" void fn_03abb798(void*, void*) {}

extern "C" void fn_03abc078(void*) {}

extern "C" void fn_03abc07c() {}

extern "C" bool fn_03abc630(void* p) { return true; }

extern "C" void* data_1047eb80;

extern "C" void* data_1047eb7c;

extern "C" void fn_03abc6e8() {
    if (data_1047eb80) {
        void* p = data_1047eb80;
        data_1047eb80 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047eb7c) {
            void* q = data_1047eb7c;
            (*(void (**)(void*, int))(*(char**)q + 20))(q, 3);
        }
        data_1047eb7c = 0;
    }
}

extern "C" void fn_03abc810(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03abc824(void* storage);

extern "C" const unsigned char data_10369c88[];

extern "C" void* data_1047eb84;

extern "C" Disposer* data_1047eb88;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10369c88;
    }
};
} // namespace

extern "C" void* fn_03abc9a4(void* heap) {
    if (data_1047eb84 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x4738, heap, 4));
        data_1047eb88 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03abc824(instance);
        }
        data_1047eb84 = instance;
    }
    return data_1047eb84;
}

extern "C" void fn_03abcadc() {}

extern "C" void fn_03abcec0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03abced4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03abcee8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03abcfbc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* data_1047eb9c;

namespace {
struct HandleFlagReleaseTarget {
    char unknown_0[0x3C];
    void* handle_3c;
    char unknown_40[0x11];
    unsigned char flag_51;
};
} // namespace

extern "C" void fn_03abd270(void* self) {
    void* handle = static_cast<HandleFlagReleaseTarget*>(self)->handle_3c;
    if (handle != 0) {
        if (static_cast<HandleFlagReleaseTarget*>(self)->flag_51 != 0) {
            fn_03ac4e2c(data_1047eb9c, handle);
        }
        static_cast<HandleFlagReleaseTarget*>(self)->flag_51 = 0;
        static_cast<HandleFlagReleaseTarget*>(self)->handle_3c = 0;
    }
}

extern "C" void fn_03abd63c(void*, void*, void*, void*) {}

extern "C" void fn_03abd934(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03abdb18(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03abdbec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03abdcc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03abdcd4(void*) {}

extern "C" float data_1047eb8c;

extern "C" void fn_03abdd44(float x) { data_1047eb8c = x; }

extern "C" float fn_03abdd50(float x) { return x * data_1047eb8c; }

extern "C" float data_1047eb90;

extern "C" void fn_03abdd60(float x) { data_1047eb90 = x; }

extern "C" void fn_03ac0e98(void*, void*, void*) {}
