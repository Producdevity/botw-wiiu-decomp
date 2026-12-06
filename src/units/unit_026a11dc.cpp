#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_026a0b48(void* object, unsigned flags) {
    teardown::destroy<fn_02674a24, 0, 0>(object, flags);
}

extern "C" unsigned char data_1010c814[];

extern "C" unsigned char data_1010c820[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02674a8c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct GuardianRoam {
    unsigned char unknown_0[32];
    void* params[2];
};

extern "C" void fn_026a1160(GuardianRoam* self) {
    SafeString key;
    fn_02674a8c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_1010c814;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010c820;
    }
    fn_030e9be0(self, &self->params[1], &key);
}

extern "C" bool fn_026a1510(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a151c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a1528(void* p) { return false; }

extern "C" bool fn_026a1530(void* p) { return false; }

extern "C" bool fn_026a1538(void* p) { return true; }

extern "C" bool fn_026a1540(void* p) { return false; }

extern "C" bool fn_026a1548(void* p) { return false; }

extern "C" bool fn_026a1550(void* p) { return true; }

extern "C" int fn_026a1568(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026a1570(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026a1590(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a1598(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c514, data_1048c518, data_1010c790, Pointer,
                            data_1048c33c, data_1048c340, data_1010c780, Pointer, data_10485ed8,
                            data_10486e88, data_1010c770, Pointer, data_10485ed0, data_10486d38,
                            data_1010c760);

extern "C" bool fn_026a15a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
