#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0306e90c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0306e920(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0306e984(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0306ea58(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_0306ed30(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" int fn_0306f908(int value, void* object) {
    *(unsigned char*)object = 0;
    return 1;
}

extern "C" void fn_030709f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03070a08(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03070adc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03070d34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104915f4, data_104915f8, data_1025c8dc, Pointer,
                            data_104867c8, data_1049160c, data_1025c8cc, Pointer, data_10485eec,
                            data_104868ec, data_1025c89c, Pointer, data_10485ee8, data_10486a8c,
                            data_1025c88c);

extern "C" bool fn_03070d48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_03070e44(void* p) { return 64; }

extern "C" void fn_030b7184(void* object, unsigned flags);

extern "C" void fn_03070e4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030b7184, 0, 0>(object, release_flags);
}

// Observed behavior: write two float components. Original type and symbol names are unknown.
extern "C" void fn_03070ea0(float* values, float x, float y) {
    values[0] = x;
    values[1] = y;
}

extern "C" void fn_03070eac(void* object, float x, float y, float z) {
    *(float*)object = x;
    *(float*)((char*)object + 8) = z;
    *(float*)((char*)object + 4) = y;
}

extern "C" void* data_1047e650;

extern "C" bool fn_03070ebc() { return data_1047e650 != 0; }

extern "C" void* data_1046bdd8;

extern "C" bool fn_03070fc4() { return (*(int*)&data_1046bdd8) != 0; }

namespace {
struct ValueByteStoreTarget {
    char unknown_0[0x1C];
    char value;
};
} // namespace

extern "C" void fn_03070fd8(int value) {
    if (data_1046bdd8 != 0) {
        static_cast<ValueByteStoreTarget*>(data_1046bdd8)->value = value;
    }
}

extern "C" unsigned char fn_03070ff0() {
    if (!data_1046bdd8)
        return 0;
    return *(unsigned char*)((char*)data_1046bdd8 + 28);
}

extern "C" void fn_03072524(unsigned value) {
    unsigned char* slot = (unsigned char*)((char*)data_1046bdd8 + 264264);
    *slot = value;
}

extern "C" void* data_1046989c;

extern "C" void fn_0307256c() {
    char* q = (char*)data_1046989c;
    if (q)
        *(unsigned*)((char*)q + 40) = 0;
}

extern "C" void fn_03072588() {
    char* q = (char*)data_1046989c;
    if (q)
        *(unsigned*)((char*)q + 40) = 2;
}

extern "C" void fn_030725a4() {
    char* q = (char*)data_1046989c;
    if (q)
        *(unsigned*)((char*)q + 40) = 3;
}

extern "C" int fn_02eb7534(void*, void*, void*);

extern "C" int fn_030884bc(void*);

extern "C" void* data_10469978;

extern "C" int fn_03072bd4(void* context) {
    int result;
    void* manager = data_10469978;
    if (manager == 0) {
        return 0;
    }
    if (fn_030884bc(0) != 0) {
        return 0x3E7;
    }
    result = 0;
    fn_02eb7534(manager, 0, &result);
    return result;
}

extern "C" int fn_02ec812c(void*);

extern "C" void* data_10469a30;

extern "C" unsigned char fn_03075c38(void) {
    int result = 0;
    if (data_10469a30 != 0 && fn_02ec812c(data_10469a30) != 0) {
        result = 1;
    }
    return result;
}

typedef int s32;

extern "C" void fn_02eb7a70(void*, void*);

extern "C" void fn_030731ec(int);

extern "C" void fn_03076e94(void* object, s32 flag) {
    if ((void*)data_10469978 != 0) {
        fn_02eb7a70(data_10469978, object);
    }
    if (flag != 0) {
        fn_030731ec(0xB);
    }
}

extern "C" bool fn_03070ebc();

extern "C" int fn_030770b4(int, void*);

namespace {
struct State {
    unsigned char unknown_0[0x1B98];
    signed char value_1b98;
};
} // namespace

extern "C" int fn_030772a0(signed char value) {
    State* state;

    if (fn_03070ebc() != 0) {
        state = 0;
        if (fn_030770b4(0, &state) != 0) {
            state->value_1b98 = value;
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_02fd7160(int, int);

extern "C" int fn_03077480(int value) {
    int found;

    if (fn_03070ebc() != 0) {
        found = 0;
        if (fn_030770b4(1, &found) != 0) {
            fn_02fd7160(found, value);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_02fd71c8(int, int);

extern "C" int fn_03077504(int value) {
    int found;

    if (fn_03070ebc() != 0) {
        found = 0;
        if (fn_030770b4(2, &found) != 0) {
            fn_02fd71c8(found, value);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_02fd735c(void*, void*);

extern "C" void fn_02fd73c4(void*, void*);

extern "C" bool fn_03070ebc(void);

extern "C" int fn_030770b4(int, void*);

extern "C" s32 fn_030776c0(void* first, void* second) {
    const void* found;

    if (fn_03070ebc() != 0) {
        found = 0;
        if (fn_030770b4(4, &found) != 0) {
            fn_02fd735c((void*)found, second);
            fn_02fd73c4((void*)found, first);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_02fd7484(int, int);

extern "C" int fn_030777a0(int value) {
    int found;

    if (fn_03070ebc() != 0) {
        found = 0;
        if (fn_030770b4(6, &found) != 0) {
            fn_02fd7484(found, value);
            return 1;
        }
    }
    return 0;
}

typedef unsigned u32;

extern "C" void fn_02f122c0(void*, unsigned);

extern "C" int fn_030801d8(int, int);

extern "C" void fn_03078234(u32 value) {
    int object = fn_030801d8(0x2E, 1);
    if (object != 0) {
        fn_02f122c0((void*)object, value);
    }
}

extern "C" int fn_03078584(void);

extern "C" int fn_0310e844(void*, void*, void*);

extern "C" void* data_1046ca84;

extern "C" void* data_1047b054;

namespace {
struct Service {
    char unknown_0[0x20];
    void* name;
    void* const* vtable;
};
} // namespace

extern "C" s32 fn_030785c4(void) {
    Service* service = (Service*)data_1047b054;

    ((s32 (*)(void*))service->vtable[7])(&service->name);
    if ((fn_0310e844(data_1046ca84, service->name, (void*)0xDCD7E698) != 0) ||
        (fn_03078584() != 0)) {
        return 0;
    }
    return 1;
}

typedef float f32;

extern "C" bool fn_03070fc4(void);

extern "C" f32 data_1025cf84;

extern "C" f32 fn_03078c50(void) {
    if (fn_03070fc4() == 0) {
        return data_1025cf84;
    }
    return (*(f32*)((char*)(data_1046bdd8) + (0x28)));
}

extern "C" f32 fn_03078c9c(void) {
    if (fn_03070fc4() == 0) {
        return data_1025cf84;
    }
    return (*(f32*)((char*)(data_1046bdd8) + (0x2C)));
}

extern "C" f32 fn_03078ce8(void) {
    if (fn_03070fc4() == 0) {
        return data_1025cf84;
    }
    return (*(f32*)((char*)(data_1046bdd8) + (0x34)));
}

extern "C" f32 fn_03078df8(void) {
    if (fn_03070fc4() == 0) {
        return data_1025cf84;
    }
    return (*(f32*)((char*)(data_1046bdd8) + (0x48)));
}

extern "C" s32 data_10549db0;

namespace {
struct Singleton {
    char unknown_0[0x20];
    char member[0x50];
    s32 value;
};
} // namespace

extern "C" s32* fn_03079638(void) {
    if (fn_03070fc4() != 0 && ((Singleton*)data_1046bdd8)->member != 0) {
        return &((Singleton*)data_1046bdd8)->value;
    }
    return &data_10549db0;
}

extern "C" void fn_03079974(int value) { *(int*)((char*)data_1046bdd8 + 156) = value; }

extern "C" int fn_03079984() { return *(int*)((char*)data_1046bdd8 + 156); }

extern "C" int fn_03079ac4() { return *(int*)((char*)data_1046bdd8 + 160); }

extern "C" void fn_03079b48(const int* value) {
    *(int*)((char*)data_1046bdd8 + 176) = value[0];
    *(int*)((char*)data_1046bdd8 + 180) = value[1];
}

extern "C" void fn_03079b64(const int* value) {
    *(int*)((char*)data_1046bdd8 + 184) = value[0];
    *(int*)((char*)data_1046bdd8 + 188) = value[1];
}

extern "C" int fn_02a2d71c(void*);

extern "C" int fn_03079b80(void);

extern "C" char* data_10463798;

extern "C" s32 fn_03079bb8(void) {
    s32 expected;
    s32 result;

    expected = fn_03079b80();
    result = 0;
    if (expected != -1) {
        result = (fn_02a2d71c(data_10463798) ^ expected) == 0;
    }
    return result;
}

extern "C" void fn_0307a248(int value) { *(int*)((char*)data_1046bdd8 + 164) = value; }

extern "C" int fn_0307a258() { return *(int*)((char*)data_1046bdd8 + 168); }

extern "C" int fn_03079c08(int, void*);

extern "C" int fn_03079ed4(int, void*);

extern "C" int fn_0307a00c(int);

extern "C" int fn_0307a198(void*);

extern "C" int fn_03089a30(void);

extern "C" unsigned char fn_0307a3ec(void) {
    int result = 0;
    if (fn_03089a30() == 0 && fn_03079c08(3, 0) != 0 &&
        ((fn_03079ed4(3, 0) != 0 && fn_0307a00c(3) != 0) || fn_0307a198(0) == 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_0307a22c(void*);

extern "C" void fn_0307a4cc(void*);

extern "C" s32 fn_0307a924(void* handle) {
    s32 id;

    if (handle == (void*)-1) {
        return 0;
    }
    id = fn_0307a22c(handle);
    if (id == -1) {
        return 0;
    }
    fn_0307a4cc((void*)id);
    return 1;
}

extern "C" int fn_02e192f4(void*);

extern "C" int fn_02e19344(void*);

extern "C" int fn_02e19354(void*);

extern "C" int fn_02e19384(void*);

extern "C" int fn_02e193c4(void*);

extern "C" s32 fn_0307b5b0(void) {
    s32 count = 0;
    if (fn_02e19354(0) != 0) {
        count = 1;
    }
    if (fn_02e193c4(0) != 0) {
        count += 1;
    }
    if (fn_02e19344(0) != 0) {
        count += 1;
    }
    if (fn_02e192f4(0) != 0) {
        count += 1;
    }
    if (fn_02e19384(0) != 0) {
        count += 2;
    }
    return count;
}

extern "C" char* data_10469878;

extern "C" int fn_0307b7f4() {
    if (!data_10469878)
        return 0;
    return *(int*)(data_10469878 + 2392);
}

extern "C" int fn_0307cb54() { return *(int*)((char*)data_1046bdd8 + 265228); }

extern "C" int fn_0307cb68() { return *(int*)((char*)data_1046bdd8 + 265312); }

extern "C" int fn_0307cb7c() { return *(int*)((char*)data_1046bdd8 + 265316); }

extern "C" void fn_03059308(void*);

extern "C" int fn_0307d1a4(void);

extern "C" s32 fn_0307d290(void) {
    if ((fn_0307d1a4() != 0) && (fn_03070fc4() != 0)) {
        fn_03059308(data_1046bdd8);
        return 1;
    }
    return 0;
}

extern "C" void fn_02e8ed94(void*, int, int, void*, void*);

extern "C" void fn_02f40838(int, int, void*);

extern "C" unsigned char data_10549fec[];

extern "C" void* data_104698d0;

extern "C" void fn_0307d9e4(s32 value) {
    fn_02f40838(2, value, data_10549fec);
    fn_02e8ed94(data_104698d0, 2, 1, 0, 0);
}

extern "C" void fn_0307da30(void* data) {
    fn_02f40838(3, -1, data);
    fn_02e8ed94(data_104698d0, 2, 1, 0, 0);
}

extern "C" unsigned char fn_02f53050();

extern "C" unsigned char fn_0307de7c() { return static_cast<unsigned char>(fn_02f53050() ^ 1u); }
