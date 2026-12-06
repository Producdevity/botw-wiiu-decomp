#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/memory.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" int fn_03a72bb8() { return 27; }

extern "C" void* fn_0434c000(void* dst, int value, unsigned size);

extern "C" void* fn_03a72e90(void* object, int value, int index) {
    return fn_0434c000(object, 0, 0x6c);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03a73004(void*);

extern "C" void* fn_03a73038(void* memory) {
    void* self = memory;
    if ((self != 0) || (self = fn_0308e578(0x6CU), self != 0)) {
        fn_03a73004(self);
    }
    return self;
}

extern "C" void fn_03a745e0(void*, void*);

extern "C" void fn_04347c50(int, int, int);

namespace {
struct StartSizeFlagTarget {
    int start;
    int size;
    char unknown_8[4];
    int value_c;
    unsigned char flags;
};
} // namespace

extern "C" int fn_03a748a4(void* self) {
    fn_03a745e0(self, 0);
    int start = static_cast<StartSizeFlagTarget*>(self)->start;
    int size = static_cast<StartSizeFlagTarget*>(self)->size;
    fn_04347c50(start + size, static_cast<StartSizeFlagTarget*>(self)->value_c, 0);
    static_cast<StartSizeFlagTarget*>(self)->flags |= 8;
    return 1;
}

extern "C" void fn_04347d28(int, int);

extern "C" void fn_03a74cf0(void* object) {
    fn_04347d28((*(int*)object) + (*(int*)((char*)object + 4)), *(int*)((char*)object + 20));
}

extern "C" void fn_03a74d6c(int value, int index) {
    if (value)
        fn_04347c50(value, index, 0);
}

typedef int s32;

extern "C" int fn_03a74d04(void*);

extern "C" void fn_03a74d6c(int, int);

extern "C" s32 fn_03a74d7c(void) {
    s32 handle = 0;
    s32 result = fn_03a74d04(&handle);
    if (handle != 0) {
        fn_03a74d6c(handle, result);
    }
    return result;
}

extern "C" unsigned char data_1047e6c1;

extern "C" void fn_03a75464() { data_1047e6c1 = 1; }

extern "C" void fn_03b3eb0c(void*, void*);

extern "C" void fn_03b4049c(void*, void*, void*);

extern "C" void* data_1047ed30;

extern "C" void* data_1047ed58;

namespace {
struct Registry {
    char unknown_0[0x14];
    void* current;
};
} // namespace

extern "C" void fn_03a75474(void* entry) {
    void* previous = ((Registry*)data_1047ed30)->current;

    fn_03b3eb0c(data_1047ed30, entry);
    fn_03b4049c(data_1047ed58, entry, previous);
}

typedef signed char s8;

extern "C" void fn_03a53e94(void);

extern "C" void fn_03a548c0(void);

extern "C" void fn_03abca44(void);

extern "C" void fn_03ac2b7c(void);

extern "C" void fn_03ad5d58(void);

extern "C" void fn_03add8bc(void);

extern "C" void fn_03ade4c0(void);

extern "C" void fn_03ae403c(void);

extern "C" void fn_03b3d8e0(void);

extern "C" void fn_03b3e8e4(void);

extern "C" void fn_03b3f334(void);

extern "C" void fn_03b403b4(void);

extern "C" s8 data_1047e6c0;

extern "C" void fn_03a754cc(void) {
    fn_03ae403c();
    fn_03b403b4();
    fn_03add8bc();
    fn_03ade4c0();
    fn_03ad5d58();
    fn_03ac2b7c();
    fn_03abca44();
    fn_03b3d8e0();
    fn_03b3e8e4();
    fn_03b3f334();
    fn_03a53e94();
    fn_03a548c0();
    data_1047e6c0 = 0;
}

extern "C" void fn_03a75524(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a75538(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a7560c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a756e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a7579c(unsigned* object) {
    if (object[2]) {
        fn_03a4d6c8(object + 2);
        object[5] = 0;
        object[6] = 0;
    }
}

typedef unsigned int u32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03a7579c(unsigned*);

extern "C" s32 data_103624d4;

namespace {
struct Layout {
    char unknown_0[0x1C];
    s32* vtable;
};
} // namespace

extern "C" void fn_03a757e4(u32* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_103624d4;
        fn_03a7579c(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

struct Opaque_03a75920 {
    unsigned char unknown_00[28];
    void* slots[8];
};

extern "C" void fn_03a75920(Opaque_03a75920* table) {
    for (int i = 0; i < 8; i++)
        table->slots[i] = 0;
}

extern "C" void fn_030c0778(void* object, unsigned flags);

extern "C" void fn_03a75b14(void* object, unsigned flags) {
    teardown::destroy<fn_030c0778, 0, 0>(object, flags);
}

extern "C" void fn_03a7718c(void*, void*, int, int) {}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486378, data_104973b0, data_10362528, Token,
                            data_10485d5c, data_10492388, data_10362518, Token, data_10485d58,
                            data_10492368, data_103624e8);

extern "C" bool fn_03a77190(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03a774c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02f4c3bc(void* context);

extern "C" void fn_03a7e894(void* context);

extern "C" void fn_03a77668(void* context) { fn_03a7e894(fn_02f4c3bc(context)); }

extern "C" char* fn_033ea150(void*);

extern "C" void fn_04347c78(void*, void*, void*);

namespace {
struct Block {
    int words[29];
};
} // namespace

extern "C" void fn_03a7768c(char* self) {
    char* source = fn_033ea150(self);
    *(Block*)(self + 0xBC) = *(Block*)(source + 0x18);
    *(int*)(self + 0xD8) = 4;
    fn_04347c78(self + 0xBC, self + 0xA8, self + 0xAC);
}

extern "C" void fn_03a77990(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_103625b4[];

extern "C" void* fn_03a786c4() { return data_103625b4; }

extern "C" void fn_03a786d0(void* object, int value, int index) {
    *(unsigned char*)((char*)object + value) = index;
}

struct UniformLocation {
    short vertex;
    short pixel;
};

// GX2SetVertexUniformReg and GX2SetPixelUniformReg.
extern "C" void fn_043486d8(unsigned int offset, unsigned int count, const void* values);

extern "C" void fn_04348590(unsigned int offset, unsigned int count, const void* values);

extern "C" void fn_03a788f8(const UniformLocation* location, void* context, unsigned int count,
                            const void* values) {
    if (location->vertex != -1) {
        fn_043486d8(location->vertex, count, values);
    }
    if (location->pixel != -1) {
        fn_04348590(location->pixel, count, values);
    }
}

extern "C" void fn_03a79040(void*, void*) {}

extern "C" void fn_03a79044(void*, void*) {}

extern "C" void fn_03a790d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a790ec(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 4) = value;
    *(unsigned char*)((char*)object + 5) = index;
}

extern "C" void fn_03a790f8(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 8) = value;
    *(unsigned char*)((char*)object + 9) = index;
}

extern "C" char* fn_03a7a528(void* context, unsigned index) {
    char* object = static_cast<char*>(context);
    switch (index) {
    case 0:
        return object + 88;
    case 1:
        return object + 108;
    case 2:
        return object + 128;
    case 3:
        return object + 148;
    default:
        return 0;
    }
}

extern "C" void fn_03a7a778(void*);

extern "C" void fn_03a7a7e0(void*);

extern "C" void fn_03a7a848(void*);

extern "C" void fn_03a7a8b0(void*);

extern "C" void fn_03a7a918(void*);

extern "C" void fn_03a7a980(void*);

extern "C" void fn_03a7a9e8(void* object) {
    fn_03a7a778(object);
    fn_03a7a7e0(object);
    fn_03a7a848(object);
    fn_03a7a8b0(object);
    fn_03a7a918(object);
    fn_03a7a980(object);
}

extern "C" char* fn_03a7add0(void* context, unsigned index) {
    char* object = static_cast<char*>(context);
    switch (index) {
    case 0:
        return object + 88;
    case 1:
        return object + 108;
    case 2:
        return object + 128;
    case 3:
        return object + 148;
    default:
        return 0;
    }
}

extern "C" void fn_03a7ae10(void*, void*, void*, void*, void*) {}

extern "C" void fn_03a7ae14(void*, void*, void*, int, void*, void*) {}

extern "C" int fn_03a7c0a0(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 0);
    if (inner == 0) {
        return 4;
    }
    return *(int*)(inner + 216);
}

extern "C" int fn_03a7c0b8(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 0);
    if (inner == 0) {
        return 4;
    }
    return *(int*)(inner + 172);
}

extern "C" int fn_03a7c0d0(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 0);
    if (inner == 0) {
        return 4;
    }
    return *(int*)(inner + 92);
}

extern "C" int fn_03a7c0e8(int* value) {
    if (*value != 0) {
        return 3;
    }
    return 4;
}

extern "C" unsigned char data_10362938[];

extern "C" unsigned char data_10362948[];

extern "C" void fn_030a5ab4(void* object, unsigned flags);

extern "C" void fn_03a7c54c(void*);

extern "C" void fn_03a7c648(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_10362938;
        (*(const void**)((char*)object + 16)) = data_10362948;
        fn_03a7c54c(object);
        fn_030a5ab4(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

struct TypedValue {
    char unknown_0[0x18];
    int type;
    char unknown_1c[0x4];
    int value;
};

extern "C" int fn_03a7e470(const TypedValue* entry) {
    if (entry->type != 4) {
        return 1;
    }
    return entry->value;
}

extern "C" void fn_03a4d6dc(void*);

extern "C" void fn_03a7ffa0(unsigned char* object) {
    if (!object[808] && *reinterpret_cast<unsigned*>(object))
        fn_03a4d6dc(object);
    object[808] = 0;
    fn_03a4d6c8(reinterpret_cast<unsigned*>(object));
}

extern "C" unsigned char data_10362a00[];

extern "C" void fn_03a75b14(void* object, unsigned flags);

extern "C" void fn_03a774c4(void* object, unsigned flags);

extern "C" void fn_03a7ffa0(unsigned char* object);

extern "C" void fn_03a7fff8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 812)) = data_10362a00;
        fn_03a7ffa0((unsigned char*)(object));
        fn_03a774c4((char*)object + 464, 2U);
        fn_03a75b14((char*)object + 20, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03a8006c(void* p, const void* q) {
    *(unsigned*)((char*)p + 16) = *(const unsigned*)((const char*)q + 144);
}

extern "C" void fn_03a77668(void*);

extern "C" void** data_1047e660;

extern "C" void fn_03a804b8(s32 address) {
    ((s32 (*)(void**))(*(void* const**)data_1047e660)[9])(data_1047e660);
    fn_03a77668((void*)(address + 0x1D0));
}

extern "C" int fn_03a81d18(unsigned value) {
    switch (value) {
    case 0:
        return 16;
    case 1:
        return 1;
    }
    return 0;
}

extern "C" unsigned char data_1047e6cc[];

extern "C" unsigned char fn_03a81f2c(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6cc + offset);
}

extern "C" unsigned char data_1047e6cd[];

extern "C" unsigned char fn_03a81f40(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6cd + offset);
}

extern "C" unsigned char data_1047e6ce[];

extern "C" unsigned char fn_03a81f88(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6ce + offset);
}

extern "C" unsigned char data_1047e6cf[];

extern "C" unsigned char fn_03a81fc4(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6cf + offset);
}

extern "C" unsigned char data_1047e6d0[];

extern "C" unsigned char fn_03a81fd8(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6d0 + offset);
}

extern "C" unsigned char data_1047e6d1[];

extern "C" unsigned char fn_03a81fec(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6d1 + offset);
}

extern "C" unsigned char data_1047e6d3[];

extern "C" unsigned char fn_03a82014(int value) {
    const int offset = value * 17;
    return *(unsigned char*)(data_1047e6d3 + offset);
}

extern "C" unsigned char data_10362a72[];

extern "C" unsigned char fn_03a83f58(int value, int index) {
    const int offset = index << 2;
    return *(unsigned char*)(data_10362a72 + offset);
}

extern "C" int fn_03a8409c(void* p) { return 256; }

extern "C" void fn_03a847d4(void*) {}

extern "C" void fn_03a77990(void* object, unsigned flags);

extern "C" void fn_03a84e18(void*);

extern "C" void fn_03a84ea0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_03a84e18(object);
        fn_03a77990((char*)object + 1328, 2U);
        fn_03a774c4((char*)object + 984, 2U);
        fn_03a75b14((char*)object + 920, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03a85ad0(int, int, int, int, int);

extern "C" void fn_03a85db4(int value, int index, int count, int extra) {
    fn_03a85ad0(value, index, 0, count, extra);
}
