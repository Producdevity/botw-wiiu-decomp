#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_036222c8(void*, void*, void*, void*, int) {}

inline void clear_word(unsigned* value) { *value = 0; }

extern "C" void fn_036222cc(unsigned char* object) {
    unsigned* values = reinterpret_cast<unsigned*>(object + 224);
    for (unsigned i = 0; i < 9; ++i)
        clear_word(values + i);
}

extern "C" void fn_03622468(void* p, unsigned char v) { *((unsigned char*)p + 16) = v; }

extern "C" void fn_036225e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_036225f4() {}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_036225f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036226cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036227b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_036227c8(const unsigned* value) { return *value; }

extern "C" void* fn_036227d0(void* p) { return (char*)p + 32; }

extern "C" unsigned fn_03622c78(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" unsigned fn_03622c80(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03622c88(void* p) { return (char*)p + 108; }

extern "C" void fn_03623850(void* p, unsigned char v) { *((unsigned char*)p + 16) = v; }

extern "C" void fn_03623858(void* p, unsigned char v) { *((unsigned char*)p + 18) = v; }

extern "C" void fn_03623860(void* p, unsigned char v) { *((unsigned char*)p + 19) = v; }

extern "C" void fn_03623a58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03623a6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03623a80(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03623a94(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03623b68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03623c3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03623c50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03623d24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03623df8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03623e54(void*, void*) {}

extern "C" char* fn_0362405c(char* self) {
    char* owner = *(char**)(self + 28);
    if (*(int*)(self + 80) == 1)
        return owner + 168;
    return owner;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104928ec, data_10495c2c, data_102fcd14, Token,
                            data_10486540, data_10492318, data_102fcd04, Token, data_10485d40,
                            data_10492348, data_102fcce4);

extern "C" bool fn_03624a88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030a7dcc(int);

extern "C" void fn_03625224(int value) { fn_030a7dcc(value); }

extern "C" void fn_030a7e80(int);

extern "C" void fn_03625228(int value) { fn_030a7e80(value); }

typedef unsigned short u16;

struct IntrusiveList;

extern "C" void fn_0308e9e8(IntrusiveList*);

extern "C" void fn_03624e58(void*);

extern "C" void fn_030a9714(void*, void*, void*);

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedListsDestroyTarget {
    char unknown_0[0x54];
    char lock[0x3C];
    u16 flags;
    char unknown_92[6];
    char outerList[0x10];
    char innerList[0x10];
};
} // namespace

extern "C" void fn_036252ec(void* object) {
    void* lock = 0;
    if (static_cast<LockedListsDestroyTarget*>(object)->flags & 1) {
        lock = static_cast<LockedListsDestroyTarget*>(object)->lock;
        fn_030bb668(lock);
    }
    fn_030a9714(object, 0, 0);
    fn_0308e9e8(reinterpret_cast<IntrusiveList*>(
        static_cast<LockedListsDestroyTarget*>(object)->innerList));
    fn_0308e9e8(reinterpret_cast<IntrusiveList*>(
        static_cast<LockedListsDestroyTarget*>(object)->outerList));
    fn_03624e58(object);
    if (lock != 0) {
        fn_030bb69c(lock);
    }
}

extern "C" void* fn_03625bf8(void* p) { return (char*)p + 4; }

extern "C" void* fn_03625c00(void* p) { return (char*)p + 20; }

extern "C" void* fn_03625c08(void* p) { return (char*)p + 36; }

extern "C" unsigned fn_03625c10(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" unsigned fn_03625c18(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned char fn_03625c78(void* p) { return *((unsigned char*)p + 56); }

extern "C" void* fn_03625d64(void* object) { return static_cast<char*>(object) + 4; }

extern "C" bool fn_03625d6c(void* p) { return true; }

extern "C" void fn_03625d78(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}
