#include "botw/memory.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"
#include "botw/ghs_intrinsics.h"
#include "botw/heap_manager.h"

namespace {
struct Owner {
    char unknown_0[0x6C];
    int override_value;
};
} // namespace

extern "C" int data_1046c86c;

extern "C" int fn_03092d38(void* owner) {
    int value = ((Owner*)owner)->override_value;
    if (value == 0) {
        return data_1046c86c + 0x24;
    }
    return value;
}

extern "C" void* fn_03092d54(void* context, void* member) { return fn_030980ac(context, member); }

extern "C" void* fn_030937cc(void* context, void* member) { return fn_030980ac(context, member); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03096a5c(void*, void*);

extern "C" unsigned char data_1025f3ec[];

extern "C" void fn_030944bc(void* self, int flags) {
    unsigned char* vtable = data_1025f3ec;
    if (self != 0) {
        *(unsigned char**)((char*)self + 28) = vtable;
        fn_03096a5c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03094704(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030947d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030947ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03094800(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030948d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030949a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03094a34(void* p) { return true; }

extern "C" void fn_03094bac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f18, data_10492350, data_1025f0ec, Token,
                            data_10485f14, data_1049234c, data_1025f0cc, Token, data_10485f10,
                            data_10491608, data_1025efec);

extern "C" bool fn_03094bc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" BufferedSafeString* fn_03094d38(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03094e0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03094ef4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct OverrideValueSource {
    char unknown_0[0x68];
    int override_value;
};
} // namespace

extern "C" int fn_0309519c(void* owner) {
    OverrideValueSource* object = static_cast<OverrideValueSource*>(owner);
    int value = object->override_value;
    if (value == 0) {
        return data_1046c86c + 0x24;
    }
    return value;
}

extern "C" void* fn_03095294(void* context, void* member) { return fn_030980ac(context, member); }

extern "C" void* fn_03095b48(void* context, void* member) { return fn_030980ac(context, member); }

extern "C" unsigned char data_1025f6ac[];

extern "C" void fn_03095ec4(void* self, int flags) {
    unsigned char* vtable = data_1025f6ac;
    if (self != 0) {
        *(unsigned char**)((char*)self + 28) = vtable;
        fn_03096a5c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_03095f24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03095f38(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0309600c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030960e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0309616c(void* p) { return true; }

extern "C" void* fn_03096278(void* context, void* member) { return fn_030980ac(context, member); }

extern "C" unsigned char data_1025f814[];

extern "C" void fn_03096964(void* self, int flags) {
    unsigned char* vtable = data_1025f814;
    if (self != 0) {
        *(unsigned char**)((char*)self + 28) = vtable;
        fn_03096a5c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_03096a3c(void* p) { return true; }

extern "C" void fn_03096ae8(int value, void* object, int index) { *(int*)object = index; }

extern "C" void fn_03096af0(int value, void* object, int index) {
    *(int*)((char*)object + 4) = index;
}

extern "C" void fn_03096cb8(int value, void* object, int index) {
    *(int*)((char*)object + 44) = index;
}

extern "C" bool fn_03097e28(int value, void* object) { return *(int*)object == value; }

extern "C" void* fn_030980ac(void* context, void* member) {
    return static_cast<unsigned char*>(member) + 8;
}

extern "C" unsigned data_10485f10;

extern "C" RuntimeTag data_10491608;

extern "C" const RuntimeVTable data_1025f824;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1025f824; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10491608;
    if (data_10485f10 == 0) {
        data_10485f10 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030983a4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" BufferedSafeString* fn_030984dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030985b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03098698(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0309876c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030991d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030992a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030993a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03099474(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03099778(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0309978c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03099860(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03099934(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_04348658(int);

extern "C" void fn_0309c56c(void* object, int value) {
    *(int*)((char*)object + 80) = value;
    fn_04348658(value);
}

extern "C" void fn_0309fab4(int);

extern "C" void fn_0309eaa0(int value) { fn_0309fab4(value + 64); }

extern "C" void fn_0309eaa8(int value) { fn_0309fab4(value + 316); }

extern "C" void fn_0309eab0(int value) { fn_0309fab4(value + 652); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_0309efb0(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[0] = 0x3000000u;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_0309eff4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[0] = 0;
        context[1] = 0xffffffffu;
    }
    return context;
}

extern "C" void fn_0309f0e8(int a0, int a1, int a2) {}

extern "C" int fn_030a078c(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 92) + 64) + 32);
}

namespace {
struct InferredInner {
    unsigned char unknown_0[64];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[92];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_030a0964(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_030a2d88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_10260910;

extern "C" float fn_030a37ec(void* p) { return data_10260910; }

extern "C" const float data_10260914;

extern "C" float fn_030a37f8(void* p) { return data_10260914; }

extern "C" int fn_030a3808(void* p) { return 128; }

extern "C" void fn_030a38f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_102609f4;

extern "C" float fn_030a4450(void* p) { return data_102609f4; }

extern "C" int fn_030a4460(void* p) { return 128; }

extern "C" void fn_030c07fc(void* object, unsigned flags);

extern "C" void fn_030a4ee0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030c07fc, 0, 0>(object, release_flags);
}

extern "C" void fn_030a5064(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030a5120(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030a5188(void* p, unsigned v) { *(unsigned*)((char*)p + 4) = v; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030a51c4(unsigned* destination, unsigned value) { *destination = value; }

struct Opaque_030a51cc;

extern "C" {
extern Opaque_030a51cc* data_1046c9f0;
}

extern "C" Opaque_030a51cc* fn_030a51cc(void) { return data_1046c9f0; }

extern "C" void* fn_030a6124(void* p) { return (char*)p + 200; }

extern "C" int fn_030a68b4(int a, int b) {
    if (a - b < 0) {
        return -1;
    }
    return 1;
}

extern "C" void fn_030a65bc(int, int, int);

extern "C" void fn_030a78e0(int value, int index) { fn_030a65bc(value, index, 4); }

extern "C" unsigned fn_030a7db4(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" int fn_030a7dbc(void* object) {
    return (*(int*)((char*)object + 28)) + (*(int*)((char*)object + 32));
}

extern "C" unsigned fn_030a7e78(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" unsigned char data_10260c94[];

extern "C" unsigned char data_10260d2c[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030a96a8(void*, int);

extern "C" void fn_030a98a8(void*);

extern "C" void fn_030a8060(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_10260d2c;
        (*(const void**)((char*)object + 24)) = data_10260c94;
        fn_030a98a8(object);
        fn_030a96a8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_030a814c(void* p) { return true; }

extern "C" bool fn_030a8154(void* p) { return true; }

extern "C" char* fn_030a84d0(char* self) {
    char* owner = *(char**)(self + 28);
    if (*(int*)(self + 80) == 1)
        return owner + 156;
    return owner;
}

extern "C" void fn_030a8ca4(int a0, int a1) {}

extern "C" bool fn_030a8ca8(void* p) { return false; }

extern "C" bool fn_030a8cb0(void* p) { return false; }

extern "C" unsigned fn_030a8df4(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" int fn_030a8dfc(void* object) {
    return (*(int*)((char*)object + 28)) + (*(int*)((char*)object + 32));
}

extern "C" unsigned fn_030a8e0c(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" unsigned char data_10260e3c[];

extern "C" unsigned char data_10260ed4[];

extern "C" void fn_030a9100(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_10260ed4;
        (*(const void**)((char*)object + 24)) = data_10260e3c;
        fn_030a98a8(object);
        fn_030a96a8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_030a91ec(void* p) { return false; }

extern "C" bool fn_030a91f4(void* p) { return true; }

typedef int s32;

extern "C" void fn_030a9dc0(void);

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_030de138(void*, void*);

extern "C" s32* data_1046c8b4;

extern "C" s32 data_10549714;

extern "C" s32 data_10549740;

extern "C" void fn_030a9e4c(void* object) {
    fn_030bb668(&data_10549740);
    data_1046c8b4 = &data_10549714;
    fn_030de138(&data_10549714, object);
    fn_030a9dc0();
    fn_030bb69c(&data_10549740);
}

struct ThreadRegistry {
    unsigned char unknown_0[0x60];
    int threadSlot;
};

struct RegisteredThread {
    unsigned char unknown_0[0x70];
    void* currentHeap;
};

extern "C" ThreadRegistry* data_1046c920;

extern "C" void* fn_0434c488(int slot);

extern "C" void* fn_030aa1ac(HeapManager* manager) {
    RegisteredThread* thread =
        static_cast<RegisteredThread*>(fn_0434c488(data_1046c920->threadSlot));
    if (thread)
        return thread->currentHeap;
    return manager->defaultHeap;
}

extern "C" void* fn_030aa420(HeapManager* manager, void* heap) {
    RegisteredThread* thread =
        static_cast<RegisteredThread*>(fn_0434c488(data_1046c920->threadSlot));
    void* previous = thread->currentHeap;
    thread->currentHeap = heap;
    return previous;
}
