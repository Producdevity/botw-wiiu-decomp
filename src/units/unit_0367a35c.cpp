#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030dfefc(void*, unsigned);

extern "C" s32 data_10302a38;

namespace {
struct Layout {
    char unknown_0[0xC];
    s32* vtable;
};
} // namespace

extern "C" void fn_03670f78(void* object, void* flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_10302a38;
        fn_030dfefc(object, 0U);
        if ((s32)flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_03671b74(void* p) { return (char*)p + 48; }

extern "C" unsigned char fn_03672318(void* p) { return *((unsigned char*)p + 1609); }

extern "C" unsigned fn_036723a0(void* p) { return *(unsigned*)((char*)p + 1528); }

extern "C" unsigned fn_03672eb8(void* p) { return *(unsigned*)((char*)p + 1532); }

extern "C" float fn_03672ec0(void* p) { return *(float*)((char*)p + 1484); }

extern "C" void fn_0363d0b8(void*);

extern "C" void fn_03661a58(void*);

namespace {
struct Entry {
    void* first;
    char unknown_4[0x14];
    void* seventh;
};
struct EntryCountTarget {
    char unknown_0[0x45C];
    unsigned count;
    char unknown_460[4];
    char* entries;
};
} // namespace

extern "C" void fn_036732a0(void* self) {
    char* object = (char*)self;
    void* first = 0;
    if (reinterpret_cast<EntryCountTarget*>(object)->count != 0) {
        first = reinterpret_cast<Entry*>(static_cast<EntryCountTarget*>(self)->entries)->first;
    }
    void* target = first;
    fn_03661a58(target);
    void* second = 0;
    if (static_cast<EntryCountTarget*>(self)->count > 6) {
        second = reinterpret_cast<Entry*>(static_cast<EntryCountTarget*>(self)->entries)->seventh;
    }
    fn_0363d0b8(second);
}

extern "C" void fn_037e6fbc(int);

extern "C" void fn_0366c228(void*);

extern "C" void fn_036771c0(char* self) {
    char* target = 0;
    *(int*)(self + 0x530) = 0;
    self[0x648] = 2;
    fn_037e6fbc((int)(self + 0x38C));
    if (*(unsigned*)(self + 0x45C) > 3) {
        target = *(char**)(*(char**)(self + 0x464) + 0xC);
    }
    fn_0366c228(target);
}

extern "C" void fn_03677560(void* object, float x) {
    *(float*)((char*)object + 1516) = x;
    *(int*)((char*)object + 1432) = 2;
    *(int*)((char*)object + 1584) = 2;
}

extern "C" void fn_03677ce8(unsigned char* object) {
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 1128);
        __DCBST(value, 0);
        unsigned replacement = 0;
        unsigned old = __LWARX(value, 0);
        if (__STWCX(value, 0, replacement))
            return;
    }
}

extern "C" float fn_03679d80(void* p) { return *(float*)((char*)p + 968); }

extern "C" void fn_0367a140(void* p) { *(int*)((char*)p + 1540) = 0; }

extern "C" void fn_0367ac90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367aca4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367acb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367accc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367ace0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0367ad40(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_0367ad90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0367ada4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0367ae78(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0367af4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b008(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0367b01c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0367b0f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0367b1c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b1d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b35c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b370(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b384(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b474(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0367b538(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0367b790(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0367b9dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0367bab0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0367bac4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0367bc88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0367bd5c(void* p) { return true; }

extern "C" bool fn_0367bd68(void* p) { return true; }

extern "C" void fn_0367bd90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0367bda4(void* p) { return true; }

extern "C" unsigned char* fn_0367be2c(unsigned char* base, unsigned index) {
    if (index < 11) {
        return base + index * 16;
    }
    return base;
}

extern "C" void* fn_0367be40(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 784;
    return base;
}
