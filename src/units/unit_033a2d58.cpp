#include "botw/flagged_accessor.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_03396334(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03393850(&accessor);
}

extern "C" bool fn_033964ac(FlaggedAccessor* accessor);

extern "C" bool fn_033965b8(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_033964ac(&accessor);
}

extern "C" bool fn_0339395c(FlaggedAccessor* accessor);

extern "C" bool fn_03396614(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_0339395c(&accessor);
}

extern "C" bool fn_033967f4(FlaggedAccessor* accessor);

extern "C" bool fn_03396900(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_033967f4(&accessor);
}

extern "C" bool fn_03393a68(FlaggedAccessor* accessor);

extern "C" bool fn_0339695c(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03393a68(&accessor);
}

extern "C" bool fn_03396dac(FlaggedAccessor* accessor);

extern "C" bool fn_033970e0(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03396dac(&accessor);
}

extern "C" bool fn_0339761c(FlaggedAccessor* accessor);

extern "C" bool fn_03397658(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_0339761c(&accessor);
}

extern "C" bool fn_03397964(FlaggedAccessor* accessor);

extern "C" bool fn_033979a0(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03397964(&accessor);
}

extern "C" bool fn_033979fc(FlaggedAccessor* accessor);

extern "C" bool fn_03397b08(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_033979fc(&accessor);
}

extern "C" bool fn_03394058(FlaggedAccessor* accessor);

extern "C" bool fn_03397c80(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03394058(&accessor);
}

extern "C" bool fn_03394164(FlaggedAccessor* accessor);

extern "C" bool fn_033981d0(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03394164(&accessor);
}

extern "C" bool fn_03398348(FlaggedAccessor* accessor);

extern "C" bool fn_033983e0(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03398348(&accessor);
}

extern "C" bool fn_03398558(FlaggedAccessor* accessor);

extern "C" bool fn_033985fc(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03398558(&accessor);
}

extern "C" bool fn_03398774(FlaggedAccessor* accessor);

extern "C" bool fn_03398824(void* proc) {
    FlaggedAccessor accessor(proc);
    return fn_03398774(&accessor);
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0339943c(void);

struct InferredObject;

extern "C" unsigned int fn_03798bf0(const void*);

extern "C" u8 fn_033996b8(struct InferredObject* object) {
    s32 result = 0;
    if (object != 0) {
        fn_03798bf0(object);
        if (fn_0339943c() != 0) {
            result = 1;
        }
    }
    return result;
}

extern "C" int fn_03399724(void*);

extern "C" int fn_03399a80(void*);

extern "C" u8 fn_03399b54(void* object) {
    s32 result;

    result = 1;
    if ((fn_03399724(object) == 0) && (fn_03399a80(object) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" int fn_03399bac(void*);

extern "C" int fn_03399f08(void*);

extern "C" u8 fn_03399fdc(void* object) {
    s32 result = 1;

    if (fn_03399bac(object) == 0 && fn_03399f08(object) == 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_037968c8(void*, int, int);

extern "C" void fn_0339a080(void* object) {
    fn_037968c8(object, 0, 1);
    fn_037968c8(object, 9, 1);
}

extern "C" void fn_0339a1a0(void* object) { fn_037968c8(object, 2, 0x1); }

extern "C" void fn_0339a1ac(void* object) { fn_037968c8(object, 2, 0x0); }

extern "C" void fn_0339a1fc(void* object) { fn_037968c8(object, 5, 0x1); }

extern "C" void fn_0339a208(void* object) { fn_037968c8(object, 5, 0x0); }

extern "C" void fn_0339a250(void* object) { fn_037968c8(object, 7, 0x1); }

extern "C" void fn_0339a25c(void* object) { fn_037968c8(object, 7, 0x0); }

extern "C" int fn_0339a30c() { return 0; }

extern "C" void* fn_0339a85c(void* context);

extern "C" int fn_0339aa80(int context) { return fn_0339a85c((void*)context) != 0; }

extern "C" int fn_0339aa80(int);

extern "C" int fn_0339aaa8(void* object) { return fn_0339aa80(*(int*)((char*)object + 1276)); }

extern "C" unsigned fn_0339ab74(void* p) {
    if (*(unsigned*)((char*)p + 4) == 26)
        return *(unsigned*)((char*)p + 0);
    return 0;
}

namespace {
struct TableAssignTarget {
    char unknown_0[0x6C];
    int* table;
};
} // namespace

extern "C" int data_1054f62c;

extern "C" void fn_0339bc74(void* object) {
    if (object != 0) {
        static_cast<TableAssignTarget*>(object)->table = &data_1054f62c;
    }
}

extern "C" int data_1046e220;

extern "C" void fn_0339c354(int value) { data_1046e220 = value; }

extern "C" int data_1046e224;

extern "C" void fn_0339c680(int value) { data_1046e224 = value; }

extern "C" int data_1046e228;

extern "C" void fn_0339c68c(int value) { data_1046e228 = value; }

extern "C" void fn_0344a064(void);

extern "C" void fn_03485e4c(void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct Owner {
    char unknown_0[0xF4];
    void* child;
};
} // namespace

extern "C" void fn_0339d744(void* object) {
    Owner* owner = (Owner*)object;
    void* child;

    if (fn_037966a8(owner) != 0) {
        fn_0344a064();
        return;
    }
    child = owner->child;
    if (child != 0) {
        fn_03485e4c(child);
    }
}

extern "C" int fn_033a2cbc(int);

extern "C" int fn_033a2d50(void* object) { return fn_033a2cbc(*(int*)((char*)object + 1276)); }

extern "C" void fn_033a35b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033a35c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033a369c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033a3770(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033a3784(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033a3798(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033a37ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033a37c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033a3894(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033a3968(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033a397c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033a3b40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033a3c14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033a3c3c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033a3d10(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033a3de4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033a409c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033a4170(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
