#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1015556c[];

extern "C" unsigned char data_10155584[];

extern "C" unsigned char data_10155554[];

extern "C" unsigned char data_10155590[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028c65a8(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn028b1154Self {
    unsigned char unknown_0[144];
    void* params[4];
};

extern "C" void fn_028b1154(Fn028b1154Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_028c65a8(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_1015556c;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10155584;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10155554;
    }
    if (true) {
        fn_030e9b44(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10155590;
    }
    fn_030e9aa8(self, &self->params[3], k);
}

extern "C" bool fn_028b1438(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028b1444(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028b1450(void* p) { return false; }

extern "C" bool fn_028b1458(void* p) { return true; }

extern "C" bool fn_028b1460(void* p) { return false; }

extern "C" bool fn_028b1468(void* p) { return true; }

extern "C" int fn_028b147c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028b1484(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028b14a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028b14ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028b14b8(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dae8, data_1048daec, data_101553d8, Pointer,
                            data_1048dae0, data_1048dae4, data_101553b8, Pointer, data_10485ed8,
                            data_10486e88, data_101553a8, Pointer, data_10485ed0, data_10486d38,
                            data_10155398);

extern "C" bool fn_028b14c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
