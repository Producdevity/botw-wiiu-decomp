#include "botw/ghs_intrinsics.h"
#include "botw/atomic.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" int fn_037f4784(void* p) { return 32; }

extern "C" int fn_037f478c(void* p) { return 4; }

extern "C" void fn_037f4838(int);

extern "C" void fn_037f4860(int value, void* object) {
    *(int*)((char*)object + 8) = value;
    fn_037f4838(value);
}

extern "C" unsigned fn_037f56e0(void* p) { return *(unsigned*)((char*)p + 112); }

extern "C" unsigned fn_037f56e8(void* p) { return *(unsigned*)((char*)p + 12); }

namespace {
struct InferredObject {
    unsigned char unknown_0[168];
    unsigned int value;
};
} // namespace

extern "C" bool fn_037f5718(const InferredObject* object) { return object->value == 1u; }

struct Opaque_037f599c {
    unsigned char unknown_0[8];
    unsigned int value;
};

extern "C" unsigned int fn_037f599c(const Opaque_037f599c* object) {
    return ((static_cast<unsigned int>(object->value) >> 15) & 0x1u);
}

extern "C" unsigned fn_037f59d0(void* p) { return *(unsigned*)((char*)p + 784); }

extern "C" unsigned char* fn_037f5f54(unsigned char* object) {
    for (;;) {
        unsigned old;
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 112);
        old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old - 1))
            return object;
    }
}

extern "C" void fn_037d88b8(int);

extern "C" void fn_037f61cc(int value) { fn_037d88b8(value + 140); }

extern "C" void fn_037f61dc(void*, void* q) { *(int*)((char*)q + 8) = 0; }

struct Opaque_037f61f8 {
    unsigned char unknown_0[8];
    unsigned int value;
};

extern "C" unsigned int fn_037f61f8(const Opaque_037f61f8* object) {
    return ((static_cast<unsigned int>(object->value) >> 16) & 0x1u);
}

extern "C" void fn_037dfb98(void*, int);

extern "C" int fn_037f59d8(void*);

namespace {
struct FlagBitOwnerTarget {
    char unknown_0[8];
    unsigned flags;
    char unknown_c[0x14 - 0xC];
    void* owner;
};
} // namespace

extern "C" void fn_037f6390(void* self) {
    int enabled = (static_cast<FlagBitOwnerTarget*>(self)->flags >> 1) & 1;
    if (enabled) {
        void* owner = static_cast<FlagBitOwnerTarget*>(self)->owner;
        fn_037dfb98(owner, -fn_037f59d8(self));
        static_cast<FlagBitOwnerTarget*>(self)->flags &= 0xfffffffd;
    }
}

extern "C" void fn_037dfba8(void*, int);

extern "C" void fn_037f89fc(void* self) {
    int enabled = (static_cast<FlagBitOwnerTarget*>(self)->flags >> 2) & 1;
    if (enabled) {
        void* owner = static_cast<FlagBitOwnerTarget*>(self)->owner;
        fn_037dfba8(owner, -fn_037f59d8(self));
        static_cast<FlagBitOwnerTarget*>(self)->flags &= 0xfffffffb;
    }
}

extern "C" void fn_037fade4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef void (*Fn)(void*);

extern "C" unsigned fn_037fadf8(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037fae34(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037faff4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037fb0c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037fb0dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037fb1c4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037fb298(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037fb41c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037fb430(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037fb444(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037fb458(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037fb52c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037fb784(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037fb798(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037fb86c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037fb940(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486274;

extern "C" RuntimeTag data_10490d7c;

extern "C" const RuntimeVTable data_1031ff58;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1031ff58; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490d7c;
    if (data_10486274 == 0) {
        data_10486274 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_037fb954(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" BufferedSafeString* fn_037fb990(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037fba64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037fba78(void* object) {
    *(int*)object = 0;
    *(int*)((char*)object + 4) = 0;
}

extern "C" BufferedSafeString* fn_037fba88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037fbb5c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_037fbcf8() { return 0; }

extern "C" int fn_037fbd00() { return 0; }

extern "C" void fn_037fbd08(int, void*) {}

extern "C" int fn_037fbd0c() { return 0; }

extern "C" void fn_037fbd14(int) {}

extern "C" int fn_037fbff0() { return 1; }

extern "C" void fn_037fbff8() {}

extern "C" void fn_037fbffc() {}

extern "C" void fn_037fc000(void*) {}

extern "C" void fn_037fc004() {}

extern "C" int fn_037fc008() { return 0; }

extern "C" int fn_037fc010() { return 4; }

extern "C" void fn_037fc018(void*, int) {}
