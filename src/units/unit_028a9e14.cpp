#include "botw/pointer_array_accessors.h"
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
struct VtableFlagOwner {
    char unknown_0[0xC];
    void* const* vtable;
    char unknown_10[0x381];
    u8 flag;
};
} // namespace

extern "C" void fn_028a9c10(void* object) {
    VtableFlagOwner* self = static_cast<VtableFlagOwner*>(object);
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

extern "C" int fn_028aa198(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028aa1a0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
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
