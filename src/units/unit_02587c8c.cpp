#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02587794(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025877e8(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_025877f0(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100e5bac;

namespace {
struct CurrentNextOwner {
    unsigned char unknown_0[0x2C];
    void* current;
    void* next;
};
} // namespace

extern "C" void fn_025878b8(void* object_ptr) {
    CurrentNextOwner* object = static_cast<CurrentNextOwner*>(object_ptr);
    void* next = object->next;
    object->current = next;
    fn_025877f0(object, next);
    fn_037b8284(object, &data_100e5bac, 0);
}

extern "C" void fn_02587c14(void*) {}

extern "C" unsigned char data_100e5c4c[];

extern "C" unsigned char data_100e5c3c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_02587c18(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e5c4c;
        fn_030e9ff4(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e5c3c;
    }
    fn_030ea03c(self, (char*)self + 36, &key);
}

extern "C" bool fn_02587fac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02587fb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02587fc4(void*) { return false; }

extern "C" bool fn_02587fcc(void*) { return false; }

extern "C" bool fn_02587fd4(void* p) { return true; }

extern "C" bool fn_02587fdc(void* p) { return false; }

extern "C" bool fn_02587fe4(void* p) { return false; }

extern "C" bool fn_02587fec(void*) { return true; }

extern "C" void fn_02587ff4(void*) {}

extern "C" int fn_02588004(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0258800c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0258802c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02588034(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb70, data_1048bb74, data_100e5b38, Token,
                            data_10485ed8, data_10486e88, data_100e5b28, Token, data_10485ed0,
                            data_10486d38, data_100e5b18);

extern "C" bool fn_02588040(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
