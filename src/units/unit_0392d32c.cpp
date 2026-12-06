#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_039265c4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0;
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_03926604(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03929990(void* object, unsigned flags);

extern "C" void fn_03926788(void* object, unsigned flags) {
    teardown::destroy<fn_03929990, 0, 0>(object, flags);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104904a0, data_10495d44, data_10339700, Token,
                            data_10490494, data_10495d40, data_103396f0, Token, data_10490490,
                            data_104957dc, data_103396e0);

extern "C" bool fn_0392691c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_039269e0(void* object) { return (*(int*)((char*)object + 40)) << 2; }

extern "C" int fn_039269ec(void* object) { return (*(int*)((char*)object + 44)) << 2; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03928090(void*);

extern "C" s32 data_10339848;

namespace {
struct Instance {
    char unknown_0[0x20];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03927098(void* object) {
    void* result;

    result = object;
    if (result == 0) {
        result = fn_0308e578(0x2CU);
    }
    if (result != 0) {
        fn_03928090(result);
        ((Instance*)result)->vtable = &data_10339848;
    }
    return result;
}

extern "C" void fn_039280f0(void* object, unsigned flags);

extern "C" void fn_039270ec(void* object, unsigned flags) {
    teardown::destroy<fn_039280f0, 0, 0>(object, flags);
}

extern "C" unsigned fn_03927458(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" unsigned fn_03927460(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" void fn_039298f4(void*);

extern "C" int data_1033994c;

namespace {
struct VtableValuePairInitTarget {
    unsigned char unknown_0[0x20];
    int* vtable;
    int first;
    int second;
};
} // namespace

extern "C" void* fn_03928090(void* memory) {
    VtableValuePairInitTarget* self = static_cast<VtableValuePairInitTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableValuePairInitTarget*>(fn_0308e578(0x2C));
    }
    if (self != 0) {
        fn_039298f4(self);
        self->vtable = &data_1033994c;
        self->first = 0;
        self->second = 0;
    }
    return self;
}

extern "C" void fn_039280f0(void* object, unsigned flags) {
    teardown::destroy<fn_03929990, 0, 0>(object, flags);
}

extern "C" int fn_039282c0(int value, int index) { return value * index; }

extern "C" unsigned fn_03928680(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" unsigned fn_03928688(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" int data_10339a10;

extern "C" void* fn_03928f44(void* memory) {
    VtableValuePairInitTarget* self = static_cast<VtableValuePairInitTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableValuePairInitTarget*>(fn_0308e578(0x2C));
    }
    if (self != 0) {
        fn_039298f4(self);
        self->vtable = &data_10339a10;
        self->first = 0;
        self->second = 0;
    }
    return self;
}

extern "C" void fn_03928fa4(void* object, unsigned flags) {
    teardown::destroy<fn_03929990, 0, 0>(object, flags);
}

extern "C" unsigned fn_03929430(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" unsigned fn_03929438(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" void fn_03929990(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10490490;

extern "C" RuntimeTag data_104957dc;

extern "C" const RuntimeVTable data_10339a80;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10339a80; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104957dc;
    if (data_10490490 == 0) {
        data_10490490 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03929ab0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_0392ac94(void* p) { return true; }

extern "C" void fn_0392bc50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0392bd74(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0392bda8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0392be7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0392bf50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0392d374(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0392d3b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0392d3fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0392d440(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0392d4bc(void* p) { return true; }

extern "C" bool fn_0392d4c8(void* p) { return true; }

extern "C" void fn_0392d4f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0392d504(void* p) { return true; }

extern "C" void fn_0392d534(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0392d5d8(void* p) { return false; }

extern "C" bool fn_0392d5e0(void* p) { return false; }

extern "C" bool fn_0392d5e8(void* p) { return true; }

extern "C" bool fn_0392d5f0(void* p) { return false; }

extern "C" unsigned char data_1059535c[];

extern "C" void* fn_0392d5f8() { return data_1059535c; }

extern "C" void fn_0392c3b0(void* object, unsigned flags);

extern "C" void fn_0392d810(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0392c3b0, 0, 0>(object, release_flags);
}

extern "C" void fn_0392d920(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0392c3b0, 0, 0>(object, release_flags);
}

extern "C" void fn_0392da30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0392c3b0, 0, 0>(object, release_flags);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_039323e0(void*, int);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039323e0((char*)object + 0x28, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0392dafc(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_0392dc0c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_039323e0(receiver + 40, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0392dc68(void* p) { return true; }

extern "C" void fn_0392dd2c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_039323e0(receiver + 40, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0392dd88(void* p) { return true; }
