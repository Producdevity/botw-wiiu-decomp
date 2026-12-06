#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_03975e64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03975e8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03975f5c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03976030(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03976104(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03976b74(void* object, int value, int index) {
    *(unsigned char*)((char*)object + value + 7676) = index;
}

extern "C" int data_1047dbb4[];

extern "C" int fn_039775f8(int value) { return data_1047dbb4[value]; }

extern "C" void fn_03978b30(void* object, int value, int index) {
    *(int*)((char*)object + (value * 372) + 4704) = index;
}

extern "C" void fn_03978b74(void* object, int value, int index) {
    *(int*)((char*)object + (value * 372) + 4708) = index;
}

extern "C" void fn_03978e40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03978e54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03978e68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03978f3c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0397a210(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0397a224(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0397a2f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0397a3cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0397a454(void* p) { return false; }

extern "C" bool fn_0397a45c(void* p) { return false; }

extern "C" bool fn_0397a464(void* p) { return false; }

extern "C" bool fn_0397a4f8(void* p) { return (*(unsigned short*)((char*)p + 2456) >> 1) & 1; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_039794d0(void*, int);

extern "C" void fn_039abaf8(void*, void*);

extern "C" void fn_03ae44f4(void*, int);

extern "C" s32 data_10348614;

extern "C" s32 data_103486d4;

namespace {
struct ResourceDestroyTarget {
    char unknown_0[0xC];
    s32* vtable;
    s32* secondaryVtable;
    char unknown_14[0xB70];
    void* resource;
    char member[1];
};
} // namespace

extern "C" void fn_0397a7cc(void* object, s32 flags) {
    if (object != 0) {
        void* resource = static_cast<ResourceDestroyTarget*>(object)->resource;
        static_cast<ResourceDestroyTarget*>(object)->vtable = &data_10348614;
        static_cast<ResourceDestroyTarget*>(object)->secondaryVtable = &data_103486d4;
        if (resource != 0) {
            fn_039abaf8(resource, object);
            static_cast<ResourceDestroyTarget*>(object)->resource = 0;
        }
        fn_03ae44f4(static_cast<ResourceDestroyTarget*>(object)->member, 2);
        fn_039794d0(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0397adf4(void* p) { return (*(unsigned short*)((char*)p + 2456) >> 1) & 1; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490b68, data_10490b6c, data_103484d0, Token,
                            data_10490b2c, data_10490b64, data_10348490, Token, data_10489478,
                            data_10490b60, data_10348480);

extern "C" bool fn_0397ae00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_0397aebc(void* p) { return 11; }

extern "C" bool fn_0397aec4(int value, int index) { return index == 1; }

extern "C" unsigned char data_10349124[];

extern "C" unsigned char data_1034911c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_03ad425c(void*, void*, void*);

extern "C" void fn_0397cc10(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10349124;
        fn_03ad425c(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1034911c;
    }
    fn_03ad425c(self, (char*)self + 116, &key);
}

extern "C" unsigned char data_10349130[];

extern "C" unsigned char data_10349140[];

extern "C" void fn_0397cc10(void*);

extern "C" void fn_0397cc84(void* self) {
    SafeString key;
    if (true) {
        fn_0397cc10(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10349130;
        fn_03ad425c(self, (char*)self + 252, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10349140;
    }
    fn_03ad425c(self, (char*)self + 352, &key);
}

namespace {
struct VTable {
    char unknown_0[0x8C];
    int (*check)(void*);
};

struct Fields {
    char unknown_0[0x48];
    int state;
    char unknown_4c[0x10];
    char member_5C[8];
    VTable* vtable;
    void* handle;
    char unknown_6c[4];
    char flag;
};
} // namespace

extern "C" void fn_0308e6d4(void*);

extern "C" void fn_0397da40(void* object) {
    if (((Fields*)object)->vtable->check(((Fields*)object)->member_5C) != 0) {
        fn_0308e6d4(((Fields*)object)->handle);
        ((Fields*)object)->flag = 0;
    }
    ((Fields*)object)->state = 0;
}

extern "C" int fn_0397dc0c() { return 0; }

extern "C" void fn_0397dc74(int);

extern "C" void fn_0397dd34(int value) { fn_0397dc74(value + 116); }

namespace {
struct InferredObject {
    unsigned char unknown_0[40];
    unsigned int value;
};
} // namespace

extern "C" bool fn_0397df70(const InferredObject* object) { return object->value == 1u; }

extern "C" unsigned fn_0397df84(int value, unsigned index) { return index >> 1; }

extern "C" void fn_0397dfd8(void* object, void* other, int index) {
    char* table = *(char**)((char*)object + 88);
    char** entry = (char**)(table + (index << 2));
    *(char**)other = *entry;
}

extern "C" void fn_0397e658(int value, int result);

extern "C" void fn_0397e94c(int value, int index) { fn_0397e658(value + 352, index); }

extern "C" void fn_0397f504(void* p) { *((unsigned char*)p + 460) = 0; }

extern "C" void fn_03980c38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_10349338[];

extern "C" void fn_0397dad8(void*);

extern "C" void fn_03980b18(void*, int);

extern "C" void fn_03980ba8(void*, int);

extern "C" void fn_03980c38(void* object, unsigned flags);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 32)) = data_10349338;
        fn_0397dad8(object);
        fn_03980ba8((char*)object + 352, 2);
        fn_03980b18((char*)object + 252, 2);
        fn_03980c38((char*)object + 116, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_03980c4c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_03ad42f0(void* context);

extern "C" void fn_03ad42bc(void* context);

extern "C" void fn_03980ccc(void* context) {
    __schedule_barrier();
    fn_03ad42f0(context);
    fn_03ad42bc(context);
}

extern "C" void fn_03980d30(void* context) {
    __schedule_barrier();
    fn_03ad42bc(context);
    fn_03ad42f0(context);
}

extern "C" void fn_0398164c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03981660(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03981680(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039816c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03981790(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039817d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039818a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03981b60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char fn_03981ca0(void* p) { return *((unsigned char*)p + 20); }

extern "C" void fn_03981ca8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char fn_03981de8(void* p) { return *((unsigned char*)p + 20); }

extern "C" bool fn_03981df0(void* p) { return true; }

extern "C" bool fn_03981dfc(void* p) { return true; }

extern "C" void fn_03981e24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03981e38(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_0398203c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_039820d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039820e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039821b8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0398228c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10349ba4[];

extern "C" void fn_03982ed0(void* object, unsigned flags);

extern "C" void fn_039822c0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_10349ba4;
        fn_03982ed0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_0398286c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03982880(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_039828b8(void* p) { return (char*)p + 124; }

extern "C" int fn_039828d0(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_039829ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03982a50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03982c50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03982c64(void* p) { return true; }

extern "C" bool fn_03982c6c(void* p) { return true; }

extern "C" void* fn_03982cb0(void* p) { return (char*)p + 64; }

extern "C" const unsigned char data_10349a84[];

extern "C" void fn_039a43b0(void* object, unsigned flags);

extern "C" void fn_03982ed0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_10349a84;
        fn_039a43b0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}
