#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1050f854;

extern "C" float data_1050f858;

extern "C" float data_1050f85c;

extern "C" unsigned data_1050f860;

extern "C" const float data_101bd320;

extern "C" const float data_101bd324;

extern "C" void fn_02bfac98() {
    data_1050f854 = 0;
    data_1050f858 = data_101bd320;
    data_1050f85c = data_101bd324;
    data_1050f860 = 0x8004efu;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

extern "C" unsigned char data_101bd460[];

extern "C" void fn_02bfacd8(void* self, int flags) {
    unsigned char* vtable = data_101bd460;
    if (self != 0) {
        *(unsigned char**)((char*)self + 36) = vtable;
        fn_037b7d90(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02bfad38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bfad44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bfad50(void* p) { return false; }

extern "C" bool fn_02bfad58(void* p) { return false; }

extern "C" bool fn_02bfad60(void* p) { return true; }

extern "C" bool fn_02bfad68(void* p) { return false; }

extern "C" bool fn_02bfad70(void* p) { return false; }

extern "C" bool fn_02bfad78(void* p) { return true; }

extern "C" int fn_02bfad90(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02bfad98(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02bfadb8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfadc0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490160, data_10490638, data_101bd310, Token,
                            data_10485ed8, data_10486e88, data_101bd300, Token, data_10485ed0,
                            data_10486d38, data_101bd2f0);

extern "C" bool fn_02bfadcc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
