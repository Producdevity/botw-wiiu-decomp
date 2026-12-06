#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

namespace {
struct InferredObject {
    unsigned char unknown_0[128];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02550c28(const InferredObject* object) { return object->value != 0; }

struct Opaque_02550ce4_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02550ce4 {
    unsigned char unknown_00[72];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_65[3];
    Opaque_02550ce4_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02550ce4(void* object) {
    Opaque_02550ce4* self = static_cast<Opaque_02550ce4*>(object);
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
}

typedef int s32;

extern "C" void fn_02550ce4(void*);

extern "C" void fn_0339bd70(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100dd2f4;

extern "C" void fn_02550f40(void** object) {
    fn_02550ce4(object);
    fn_0339bd70(*object);
    fn_037b8284(object, &data_100dd2f4, 0);
}

namespace {
typedef int (*Method)(void*);

struct VirtualObject {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" int data_100dd39c;

extern "C" void fn_02551664(void* object) {
    fn_02550ce4(object);
    ((Method)((VirtualObject*)object)->vtable[69])(object);
    fn_037b8284(object, &data_100dd39c, 0);
}

extern "C" void fn_025518e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02551908(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02551bbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02551bc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02551bd4(void* p) { return false; }

extern "C" bool fn_02551bdc(void* p) { return false; }

extern "C" bool fn_02551be4(void* p) { return true; }

extern "C" bool fn_02551bec(void* p) { return false; }

extern "C" bool fn_02551bf4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02551c0c(const void* object) {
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

extern "C" void* fn_02551c14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02551c34(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02551c3c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_02551c4c(void* object) {
    int offset = 45;
    char* flag = (char*)object + 40;
    *flag = 0;
    *((char*)object + 44) = 0;
    *((char*)object + offset) = 0;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b3b8, data_1048b3bc, data_100dd258, Token,
                            data_10485ed8, data_10486e88, data_100dd248, Token, data_10485ed0,
                            data_10486d38, data_100dd1d0);

extern "C" bool fn_02551c60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
