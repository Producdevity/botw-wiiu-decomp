#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02588834(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e600c[];

extern "C" void* fn_02588840(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e600c;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(40);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
            *(unsigned*)(m1 + 28) = 0;
            *(unsigned*)(m1 + 32) = 0;
            *(unsigned*)(m1 + 36) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 72;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
        }
    }
    *(unsigned*)((char*)storage + 84) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02588910(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02589108(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02589114(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02589120(void* p) { return false; }

extern "C" bool fn_02589128(void* p) { return false; }

extern "C" bool fn_02589130(void* p) { return true; }

extern "C" bool fn_02589138(void* p) { return false; }

extern "C" bool fn_02589140(void* p) { return false; }

extern "C" bool fn_02589148(void* p) { return true; }

extern "C" int fn_02589160(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02589168(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02589188(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02589190(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb88, data_1048bb8c, data_100e5f7c, Token,
                            data_10485ed8, data_10486e88, data_100e5f6c, Token, data_10485ed0,
                            data_10486d38, data_100e5f5c);

extern "C" bool fn_0258919c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
