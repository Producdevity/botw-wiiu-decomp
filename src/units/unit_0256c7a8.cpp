#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0317f638(void* resource);

extern "C" void fn_0256b8ec(void** object);

extern "C" void fn_0256b9b0(void** object) {
    void* resource = *(void**)((char*)*object + 0x38C);
    if (resource != 0) {
        fn_0317f638(resource);
    }
    fn_0256b8ec(object);
}

struct Opaque_0256b9f4_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_0256b9f4 {
    unsigned char unknown_00[88];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_75[3];
    Opaque_0256b9f4_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0256b9f4(Opaque_0256b9f4* self) {
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
}

extern "C" bool fn_0256cafc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0256cb08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256cb14(void* p) { return false; }

extern "C" bool fn_0256cb1c(void* p) { return false; }

extern "C" bool fn_0256cb24(void* p) { return true; }

extern "C" bool fn_0256cb2c(void* p) { return false; }

extern "C" bool fn_0256cb34(void* p) { return true; }

extern "C" int fn_0256cb4c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0256cb54(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0256cb74(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0256cb7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba8c, data_1048ba88, data_100e20ac, Token,
                            data_10485ed8, data_10486e88, data_100e209c, Token, data_10485ed0,
                            data_10486d38, data_100e208c);

extern "C" bool fn_0256cb8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
