#include "botw/byte_flags.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_02ef784c(void* object) {
    *(unsigned char*)((char*)object + 25) = *(unsigned char*)((char*)object + 24);
}

typedef int s32;

extern "C" void* fn_0308e5a0(unsigned, void*, int);

extern "C" int fn_037e5ec0(void*);

namespace {
struct Holder {
    void* object;
    s32 value;
};
} // namespace

extern "C" void fn_02ef7a20(void* holder, s32 value, void* heap) {
    void* object;

    object = fn_0308e5a0(0x30U, heap, 4);
    if (object != 0) {
        object = (void*)(fn_037e5ec0(object));
    }
    ((Holder*)holder)->object = object;
    ((Holder*)holder)->value = value;
}

typedef unsigned char u8;

struct LinkedHolder;

extern "C" void* fn_037e61a8(LinkedHolder*);

extern "C" u8 fn_02ef7a78(struct LinkedHolder** holder) {
    struct LinkedHolder* linked;
    s32 result;

    linked = *holder;
    result = 0;
    if ((linked != 0) && (fn_037e61a8(linked) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_037e71a0(void*);

extern "C" u8 fn_02ef7ac0(void** objectSlot) {
    s32 result;
    void* object;

    object = *objectSlot;
    result = 1;
    if ((object != 0) && (fn_037e71a0(object) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" void fn_02ef7ba0(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" void fn_037e6fbc(int);

namespace {
struct Owner {
    ByteFlags* flags;
    unsigned char unknown_4[8];
    s32 index;
};
} // namespace

extern "C" void fn_02ef7c98(void* owner) {
    ByteFlags* flags;

    flags = ((Owner*)owner)->flags;
    if (flags != 0) {
        if (fn_037e5f50(flags) != 0) {
            fn_037e6fbc((s32)((Owner*)owner)->flags);
        }
        ((Owner*)owner)->index = -1;
    }
}

extern "C" int fn_02ef7b08(void*);

extern "C" void fn_02ef7ba0(void*, unsigned);

extern "C" void fn_02ef7c98(void*);

extern "C" const unsigned char data_10263a00[];

namespace {
struct ByteStoreTarget {
    char unknown_0[0x10];
    u8* target;
};
} // namespace

extern "C" void fn_02ef7ce8(void* object) {
    if (fn_02ef7b08(object) != 0) {
        fn_02ef7c98(object);
        *static_cast<ByteStoreTarget*>(object)->target = data_10263a00[0];
        fn_02ef7ba0(object, 6U);
    }
}

extern "C" void fn_02ef9f20(void* context);

extern "C" void fn_02efa5cc(void* context);

extern "C" void fn_02efacec(void* context) {
    __schedule_barrier();
    fn_02ef9f20(context);
    fn_02efa5cc(context);
}

extern "C" void fn_02efaf08(void* p) { *((unsigned char*)p + 32662) = 0; }

extern "C" void fn_02efaf14(void* p) { *((unsigned char*)p + 32662) = 0; }

extern "C" unsigned char fn_02efbd30(void* p) { return *((unsigned char*)p + 32663); }

extern "C" unsigned char fn_02efc060(void* p) { return *((unsigned char*)p + 32661); }

extern "C" unsigned char fn_02efc068(void* p) { return *((unsigned char*)p + 32662); }

extern "C" unsigned char data_10469b40;

extern "C" void fn_02efee70() { data_10469b40 = 1; }

extern "C" void fn_02eaa638(void*, unsigned char);

extern "C" void fn_02efaf08(void*);

extern "C" void fn_02f03938(void*);

extern "C" void* data_104698f8;

extern "C" void fn_02f0398c(void* object) {
    fn_02f03938(object);
    fn_02eaa638(data_104698f8, 0U);
    fn_02efaf08((char*)object + 0x484);
}

extern "C" void fn_02efaf14(void*);

extern "C" void fn_02f039d0(void* object) {
    fn_02f03938(object);
    fn_02eaa638(data_104698f8, 0U);
    fn_02efaf14((char*)object + 0x484);
}

extern "C" void fn_02f03dac(void* object) { *(unsigned char*)((char*)object + 34304) = 1; }

extern "C" int fn_02f0433c(void* object) { return *(int*)((char*)object + 34476); }

extern "C" int fn_02f044a4(void* object) {
    return ((*(unsigned char*)((char*)object + 34571)) >> 4) & 1;
}

extern "C" bool fn_02f044b4(void* p) { return *(unsigned*)((char*)p + 34484) == 1; }

extern "C" int fn_02f044e4(void* object) {
    return ((*(unsigned char*)((char*)object + 34571)) >> 5) & 1;
}

extern "C" int fn_02f044f4(void* object) {
    return ((*(unsigned char*)((char*)object + 34571)) >> 7) & 1;
}

extern "C" unsigned char fn_02efbd30(void* p);

extern "C" unsigned char fn_02f0489c(void* object) { return fn_02efbd30((char*)object + 1156); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f04f8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f05060(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f053b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f053c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f053dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f054d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f055ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f055c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f05694(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f05768(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f05788(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f0585c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f05930(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02f05c58(void* p) { return (char*)p + 76; }
