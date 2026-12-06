#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101de398[];

extern "C" void* fn_02cfef18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101de398;
    return storage;
}

extern "C" bool fn_02cffc4c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cffc58(void*) { return false; }

extern "C" bool fn_02cffc60(void*) { return false; }

extern "C" bool fn_02cffc68(void* p) { return true; }

extern "C" void fn_02cffc70(void*) {}

extern "C" bool fn_02cffc74(void* p) { return false; }

extern "C" bool fn_02cffc7c(void* p) { return false; }

extern "C" bool fn_02cffc84(void*) { return true; }

extern "C" void fn_02cffc8c(void*) {}

extern "C" int fn_02cffc9c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02cffca4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02cffcc4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02cffccc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901e0, data_10491188, data_101de208, Token,
                            data_10485ed8, data_10486e88, data_101de1f8, Token, data_10485ed0,
                            data_10486d38, data_101de1e8);

extern "C" bool fn_02cffcd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
