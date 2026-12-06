#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_039cf500(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct State {
    unsigned char unknown_0[1188];
    unsigned char value;
};
struct Object {
    unsigned char unknown_0[560];
    const State* state;
};
} // namespace

extern "C" bool fn_039cf920(const Object* object) {
    return object->state != 0 && object->state->value != 0;
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_0399c200(void*, void*, void*);

extern "C" int fn_039cf8c0(void*, void*, void*);

extern "C" void fn_03a5add8(void*, void*, int);

extern "C" void fn_03a5b498(void*, void*, int, void*, void*);

namespace {
struct Target {
    unsigned char unknown_0[0x4A4];
    u8 pending;
};

struct Owner {
    unsigned char unknown_0[0x230];
    Target* target;
};

struct Request {
    u8 kind;
    unsigned char unknown_1[0x1AF];
    void* payload;
};
} // namespace

extern "C" void fn_039cf948(void* owner, void* context, void* request) {
    Target* target;

    if (fn_039cf8c0(owner, context, request) != 0) {
        fn_03a5b498(((Owner*)owner)->target, context, (s32)((Request*)request)->kind,
                    ((Request*)request)->payload, 0);
    }
    target = ((Owner*)owner)->target;
    if ((s32)target->pending != 0) {
        fn_03a5add8(target, context, (s32)((Request*)request)->kind);
        fn_0399c200(request, context, 0);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_039d2054(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 1;
    }
    return context;
}

extern "C" void fn_039d20bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_039d20d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039d21a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039d2278(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039d22c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039d22d8(char* self, char* other, int mask) {
    char* base = other;
    short offset = 4;
    char* field = self + 36;
    *(short*)field = (*(unsigned short*)(base + offset) & (unsigned short)mask) != 0;
}

extern "C" void fn_039d2308(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039d231c(char* self, char* other, int mask) {
    char* base = other;
    short offset = 4;
    char* field = self + 36;
    *(short*)field = (*(unsigned short*)(base + offset) & (unsigned short)mask) != 0;
}

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e808(ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[436];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 452 ? 1 : -1];

} // namespace

extern "C" void fn_039d234c(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e808(link);
    --owner->count;
}

extern "C" void fn_039d238c(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e808(link);
    --owner->count;
}

extern "C" unsigned char data_10352af8[];

extern "C" void* fn_039d23cc(void* storage) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    *(const void**)((char*)storage + 64) = data_10352af8;
    {
        char* m1 = (char*)storage;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 12;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
        }
    }
    {
        char* m3 = (char*)storage + 24;
        if (!m3)
            m3 = (char*)fn_0308e578(12);
        if (m3) {
            *(unsigned*)(m3) = 0;
            *(unsigned*)(m3 + 4) = 0;
            *(unsigned*)(m3 + 8) = 0;
        }
    }
    {
        char* m4 = (char*)storage + 36;
        if (!m4)
            m4 = (char*)fn_0308e578(12);
        if (m4) {
            *(unsigned*)(m4) = 0;
            *(unsigned*)(m4 + 4) = 0;
            *(unsigned*)(m4 + 8) = 0;
        }
    }
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" unsigned char data_10352b08[];

extern "C" void* fn_039d2928(void* storage) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    *(const void**)((char*)storage + 64) = data_10352b08;
    {
        char* m1 = (char*)storage;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 12;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
        }
    }
    {
        char* m3 = (char*)storage + 24;
        if (!m3)
            m3 = (char*)fn_0308e578(12);
        if (m3) {
            *(unsigned*)(m3) = 0;
            *(unsigned*)(m3 + 4) = 0;
            *(unsigned*)(m3 + 8) = 0;
        }
    }
    {
        char* m4 = (char*)storage + 36;
        if (!m4)
            m4 = (char*)fn_0308e578(12);
        if (m4) {
            *(unsigned*)(m4) = 0;
            *(unsigned*)(m4 + 4) = 0;
            *(unsigned*)(m4 + 8) = 0;
        }
    }
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" int fn_039d5d50(void*);

extern "C" int fn_039d3cfc(void*);

extern "C" int fn_039d3d28(void*);

extern "C" void fn_03b07154(void*);

extern "C" void fn_03b01294(void*);

extern "C" void fn_03980998(int);

extern "C" void fn_039d5df8(char* self) {
    if (fn_039d5d50(self) != 0) {
        fn_03b07154(*(void**)(self + 0x39C));
    }
    if (fn_039d3cfc(self) != 0) {
        fn_03b01294(*(void**)(self + 0x384));
    }
    if (fn_039d3d28(self) != 0) {
        fn_03980998(*(int*)(self + 0x388));
    }
}

extern "C" void fn_039d8468(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039d847c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039d8550(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039d8624(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039d8794(void* p) {
    *(short*)((char*)p + 468) = -1;
    *(unsigned short*)((char*)p + 482) = 0;
    *(unsigned short*)((char*)p + 480) = 0xffff;
    *(unsigned*)((char*)p + 472) = 0;
}

extern "C" void fn_039d89bc(void* p) {
    *(short*)((char*)p + 492) = -1;
    *(unsigned short*)((char*)p + 506) = 0;
    *(unsigned short*)((char*)p + 504) = 0xffff;
    *(unsigned*)((char*)p + 496) = 0;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[552];
    unsigned int value;
};
} // namespace

extern "C" bool fn_039d9944(const InferredObject* object) { return object->value != 0; }

extern "C" unsigned* fn_039daaac(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 1;
    }
    return context;
}

extern "C" void fn_039e16ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039e16d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039e16e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039e18c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039e1aa8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039e1b7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039e1c50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
