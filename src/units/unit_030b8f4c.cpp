#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_tag_query.h"
#include "botw/buffered_safe_string.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104867c8, data_1049160c, data_1027a4b4, Token,
                            data_10485eec, data_104868ec, data_1027a43c, Token, data_10485ee8,
                            data_10486a8c, data_1027a42c);

extern "C" bool fn_030b6ed8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030b7184(void* object, unsigned flags);

extern "C" void fn_030b6f94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030b7184, 0, 0>(object, release_flags);
}

extern "C" int fn_030b6fe8(void* p) { return 128; }

extern "C" void fn_030b70e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1027a5ac[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0308e6d4(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)object) = data_1027a5ac;
        if ((*(int*)((char*)object + 16)) & 1) {
            fn_0308e6d4((*(void**)((char*)object + 4)));
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_030b7184(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030b6ff0(void*, void*);

extern "C" unsigned char data_1027a664[];

extern "C" void fn_030b75a8(void* self, int flags) {
    unsigned char* vtable = data_1027a664;
    if (self != 0) {
        *(unsigned char**)((char*)self + 28) = vtable;
        fn_030b6ff0(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" unsigned data_10485ee8;

extern "C" RuntimeTag data_10486a8c;

extern "C" const RuntimeVTable data_1027a53c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027a53c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486a8c;
    if (data_10485ee8 == 0) {
        data_10485ee8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030b7608(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" int fn_030b76bc(void* p) { return 4; }

extern "C" void fn_030b77d4(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1027a75d;

namespace {
struct Owner {
    char unknown_0[0x28];
    void* defaultTarget;
    void* target;
};
} // namespace

extern "C" void* fn_030b815c(void* object, void* target) {
    struct {
        const void* first;
        const void* second;
    } pair;
    Owner* owner = (Owner*)object;
    void* previous = owner->target;
    if (target == 0) {
        target = owner->defaultTarget;
    }
    owner->target = target;
    pair.second = &data_10263910;
    pair.first = &data_1027a75d;
    fn_030b77d4(object, target, &pair.first);
    return previous;
}

extern "C" void fn_030b8338(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_030b83cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030b84a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030b8574(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_030b86ec(void* p) { return false; }

extern "C" bool fn_030b86f4(void* p) { return false; }

extern "C" bool fn_030b8f44(void* p) { return true; }
