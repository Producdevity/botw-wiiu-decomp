#include "botw/teardown.h"
#include "botw/memory.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03b227f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b228a8(void* p) { return true; }

extern "C" bool fn_03b228d8(void* p) { return true; }

extern "C" bool fn_03b228e4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03b22974(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = 512;
        context[1] = 59;
        context[2] = 21;
    }
    return context;
}

extern "C" void fn_03a4d6dc(void*);

extern "C" void fn_03b22da8(unsigned* object) {
    if (object[639]) {
        fn_03a4d6dc(object + 639);
        fn_03a4d6c8(object + 639);
    }
}

namespace {
struct MemberVtableDestroyTarget {
    char unknown_0[4];
    void* member;
    int* vtable;
};
} // namespace

extern "C" void fn_0308e6d0(void*);

extern "C" int data_10372740;

extern "C" void fn_03b2458c(void* object, int flags) {
    MemberVtableDestroyTarget* view = static_cast<MemberVtableDestroyTarget*>(object);
    if (object != 0) {
        view->vtable = &data_10372740;
        fn_0308e6d0(view->member);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_03b252ec(void* p) { return false; }

extern "C" bool fn_03b25368(void* p) { return true; }

extern "C" int fn_03b25370(void* p) { return 2; }

extern "C" bool fn_03b25378(void* p) { return false; }

extern "C" void fn_03b257b0(unsigned char* object) {
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 8);
        __DCBST(value, 0);
        unsigned replacement = 0;
        unsigned old = __LWARX(value, 0);
        if (__STWCX(value, 0, replacement))
            return;
    }
}

extern "C" void* fn_03b27054(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_03b278a0(void*, void*) {}

extern "C" void fn_03b27b48(void*, void*, void*, void*) {}

extern "C" void fn_03b27f1c(void*, void*, void*) {}

extern "C" void fn_03b27f20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b27f34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b2805c(void* p) { return true; }

extern "C" bool fn_03b28068(void* p) { return true; }

extern "C" void fn_03b28090(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b292cc(void* object) {
    *(int*)((char*)object + 2600) = 0;
    *(int*)((char*)object + 2604) = 0;
}

extern "C" const unsigned char data_10373efc[];

extern "C" void fn_03b29504(void* object, unsigned flags);

extern "C" void fn_03b29828(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_10373efc;
        fn_03b29504(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03b39bb4(void*);

namespace {
struct Dispatch {
    char unknown_0[0xFC];
    void (*handler)(void*);
};

struct Owner {
    char unknown_0[0x18];
    Dispatch* dispatch;
    char unknown_1c[0x14];
    bool active;
};
} // namespace

extern "C" void fn_03b2b364(Owner* self) {
    if (self->active) {
        fn_03b39bb4(reinterpret_cast<char*>(self) + 0xEC);
        void (*handler)(void*) = self->dispatch->handler;
        handler(self);
    }
}

extern "C" void fn_03b2c52c(void* object, int value) {
    void* self = object;
    if (self != 0 || (self = fn_0308e578(0xC)) != 0) {
        *(int*)((char*)self + 4) = 0;
        *(int*)((char*)self + 8) = value;
        *(int*)((char*)self + 0) = 0;
    }
}

extern "C" void fn_03b3012c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b30140(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03b30164(void* p) { return (char*)p + 124; }

extern "C" int fn_03b3017c(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_03b3019c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b301b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b301c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10372e3c[];

extern "C" void fn_03a90c4c(void* object, unsigned flags);

extern "C" void fn_03b301ec(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10372e3c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a90c4c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03b3024c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b30260(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10372ea4[];

extern "C" void fn_03b296fc(void* object, unsigned flags);

extern "C" void fn_03b30274(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10372ea4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03b296fc(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03b302d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03b302e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b303bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03b30614(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b30798(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b307ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03b307c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b30894(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03b30968(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03b30b48(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b30c1c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03b30cf0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03b30d04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b30dd8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03b30ec0(void* p) { return true; }

extern "C" bool fn_03b30ec8(void* p) { return true; }

extern "C" unsigned data_10490ba4;

extern "C" RuntimeTag data_10493bd8;

extern "C" const RuntimeVTable data_10372cf4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10372cf4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10493bd8;
    if (data_10490ba4 == 0) {
        data_10490ba4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03b30ef0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490bb4, data_104974e8, data_10372e94, Token,
                            data_10490bac, data_10493bcc, data_10372e74, Token, data_10490ba4,
                            data_10493bd8, data_10372cf4);

extern "C" bool fn_03b31090(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_03b31244(void* p) { return (char*)p + 64; }
