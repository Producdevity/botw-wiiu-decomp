#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void fn_0249c698(struct ProcLink* object, s32 flags) {
    if (object != 0) {
        fn_0378c734(object);
        fn_0378c734(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct Fn0249c8e4Self {
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02e1a788(void*, void*, void*);

extern "C" void fn_02e1a7b8(void*, void*, void*);

extern "C" void fn_0249c8e4(void* object, void* value) {
    Fn0249c8e4Self* pair = (Fn0249c8e4Self*)object;
    fn_02e1a788(pair->first, value, 0);
    fn_02e1a7b8(pair->second, value, 0);
}

namespace {
struct Pair {
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02e1a728(void*, void*, void*);

extern "C" void fn_02e1a758(void*, void*, void*);

extern "C" void fn_0249c934(void* object, void* value) {
    Pair* pair = (Pair*)object;
    fn_02e1a728(pair->first, value, 0);
    fn_02e1a758(pair->second, value, 0);
}

namespace {
struct Fn0249c984Self {
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02e1a638(void*, void*, void*);

extern "C" void fn_02e1a668(void*, void*, void*);

extern "C" void fn_0249c984(void* object, void* value) {
    Fn0249c984Self* pair = (Fn0249c984Self*)object;
    fn_02e1a638(pair->first, value, 0);
    fn_02e1a668(pair->second, value, 0);
}

namespace {
struct Fn0249caf4Self {
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02e18c7c(void*, void*, void*);

extern "C" void fn_02e18cdc(void*, void*, void*);

extern "C" void fn_0249caf4(void* object, void* value) {
    Fn0249caf4Self* pair = (Fn0249caf4Self*)object;
    fn_02e18c7c(pair->first, value, 0);
    fn_02e18cdc(pair->second, value, 0);
}

namespace {
struct Fn0249cb44Self {
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02e18bec(void*, void*, void*);

extern "C" void fn_02e18c4c(void*, void*, void*);

extern "C" void fn_0249cb44(void* object, void* value) {
    Fn0249cb44Self* pair = (Fn0249cb44Self*)object;
    fn_02e18bec(pair->first, value, 0);
    fn_02e18c4c(pair->second, value, 0);
}

namespace {
struct Fn0249cb94Self {
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02e18b5c(void*, void*, void*);

extern "C" void fn_02e18bbc(void*, void*, void*);

extern "C" void fn_0249cb94(void* object, void* value) {
    Fn0249cb94Self* pair = (Fn0249cb94Self*)object;
    fn_02e18b5c(pair->first, value, 0);
    fn_02e18bbc(pair->second, value, 0);
}

extern "C" void fn_0249cd14(void* object, int value, int index) {
    *(int*)object = value;
    *(int*)((char*)object + 4) = index;
}

extern "C" int data_100c4d80[];

extern "C" int fn_024a03dc(char* self) {
    unsigned index = *(unsigned*)(self + 2360);
    if (index < 3)
        return data_100c4d80[index];
    return 1;
}

extern "C" void* fn_024a15e4(void* p) { return (char*)p + 1916; }

extern "C" void* fn_024a15ec(void* p) { return (char*)p + 1904; }

extern "C" unsigned char fn_024a15f4(void* p) { return *((unsigned char*)p + 1952); }

extern "C" void fn_024a85b4(struct ProcLink* object, s32 flags) {
    if (object != 0) {
        fn_0378c734(object);
        fn_0378c734(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03485f68(void*);

namespace {
struct Object {
    unsigned char unknown_0[0x9A0];
    void* first;
    void* second;
    void* third;
};
} // namespace

extern "C" void fn_024a8acc(void* object) {
    void* first;
    void* second;
    void* third;

    first = ((Object*)object)->first;
    if (first != 0) {
        fn_03485f68(first);
    }
    second = ((Object*)object)->second;
    if (second != 0) {
        fn_03485f68(second);
    }
    third = ((Object*)object)->third;
    if (third != 0) {
        fn_03485f68(third);
    }
}

extern "C" void fn_024a6700(void* context);

extern "C" void fn_024aa068(void* context);

extern "C" void fn_024aa09c(void* context) {
    __schedule_barrier();
    fn_024a6700(context);
    fn_024aa068(context);
}

extern "C" void fn_024b579c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024b58ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_024b5a54(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024b5b28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_024b5c34(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024b5d08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_024b5d2c(void* p) { return false; }

extern "C" const float data_100c4f90;

extern "C" float fn_024b5d70(void* p) { return data_100c4f90; }

extern "C" bool fn_024b5d7c(void* p) { return false; }

extern "C" bool fn_024b5d84(void* p) { return false; }

extern "C" bool fn_024b5d94(void* p) { return false; }

extern "C" int fn_024b60f8() { return 100; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486440, data_104864a4, data_100c4c58, Pointer,
                            data_10486348, data_104864bc, data_100c4c08, Pointer, data_10485cd8,
                            data_10485cdc, data_100c4bf8, Pointer, data_10485cd0, data_10485cd4,
                            data_100c4aa0);

extern "C" bool fn_024b6100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_024b63f0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}
