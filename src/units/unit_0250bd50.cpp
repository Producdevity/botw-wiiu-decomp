#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x2C));
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0250aed0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0250af2c(void* p) { return true; }

typedef int s32;

extern "C" void fn_0250b0cc(void*);

extern "C" void fn_0378b19c(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100d2efc;

extern "C" void fn_0250ba74(void** object) {
    fn_0250b0cc(object);
    fn_0378b19c(*object, 0);
    fn_037b8284(object, &data_100d2efc, 0);
}

extern "C" int fn_0378c7b0(void*);

extern "C" void fn_0378c840(void*);

namespace {
struct Object {
    char unknown_0[0x2C];
    int link_2c;
    unsigned char flag_30;
};
} // namespace

extern "C" void fn_0250bc7c(void* object) {
    if (fn_0378c7b0(&static_cast<Object*>(object)->link_2c) != 0) {
        fn_0378c840(&static_cast<Object*>(object)->link_2c);
    }
    if (static_cast<Object*>(object)->link_2c != 0 || static_cast<Object*>(object)->flag_30 != 0) {
        fn_0378c734(reinterpret_cast<ProcLink*>(&static_cast<Object*>(object)->link_2c));
    }
}

extern "C" unsigned char data_100d2f24[];

extern "C" unsigned char data_100d2f14[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0250bcdc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d2f24;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d2f14;
    }
    fn_030e9aa8(self, (char*)self + 36, &key);
}

extern "C" void fn_0250bdc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0250bdd8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0250bdec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0250bec0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0250c0a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0250c0ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250c0b8(void* p) { return false; }

extern "C" bool fn_0250c0c0(void* p) { return false; }

extern "C" bool fn_0250c0c8(void* p) { return true; }

extern "C" bool fn_0250c0d0(void* p) { return false; }

extern "C" bool fn_0250c0d8(void* p) { return false; }

extern "C" bool fn_0250c0e0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0250c0f8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0250c100(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0250c120(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250c128(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b580, data_1048b584, data_100d2e3c, Token,
                            data_10485ed8, data_10486e88, data_100d2dc4, Token, data_10485ed0,
                            data_10486d38, data_100d2db4);

extern "C" bool fn_0250c134(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
