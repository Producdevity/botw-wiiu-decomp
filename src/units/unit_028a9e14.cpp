#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028a999c(const unsigned char*) { return true; }

extern "C" void fn_028c32d4(void* object, unsigned flags);

extern "C" void fn_028a9a40(void* object, unsigned flags) {
    teardown::destroy<fn_028c32d4, 0, 0>(object, flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_028c3be0(void*);

namespace {
struct Object {
    char unknown_0[0xC];
    void* const* vtable;
    char unknown_10[0x381];
    u8 flag;
};
} // namespace

extern "C" void fn_028a9c10(void* object) {
    Object* self = (Object*)object;
    fn_028c3be0(object);
    if (self->flag == 0) {
        ((s32 (*)(void*))self->vtable[85])(object);
    }
}

extern "C" bool fn_028aa148(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028aa154(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028aa160(void* p) { return false; }

extern "C" bool fn_028aa168(void* p) { return false; }

extern "C" bool fn_028aa170(void* p) { return true; }

extern "C" bool fn_028aa178(void* p) { return false; }

extern "C" bool fn_028aa180(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028aa198(const void* object) {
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

extern "C" void* fn_028aa1a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028aa1c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028aa1c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028aa1dc(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dab0, data_1048dab4, data_1015470c, Pointer,
                            data_1048daa8, data_1048daac, data_101546fc, Pointer, data_1048daa0,
                            data_1048daa4, data_1015469c, Token, data_10485ed8, data_10486e88,
                            data_1015468c, Token, data_10485ed0, data_10486d38, data_1015467c);

extern "C" bool fn_028aa1ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
