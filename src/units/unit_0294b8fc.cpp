#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016d288[];

extern "C" void* fn_0294b628(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1016d288;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0294b68c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0294b6e0(void*, void*) { return true; }

extern "C" void fn_0294b8f4(void*) {}

extern "C" unsigned data_104f2f68;

extern "C" float data_104f2f6c;

extern "C" float data_104f2f70;

extern "C" unsigned data_104f2f74;

extern "C" const float data_1016d280;

extern "C" const float data_1016d284;

extern "C" void fn_0294b8fc() {
    data_104f2f68 = 0;
    data_104f2f6c = data_1016d280;
    data_104f2f70 = data_1016d284;
    data_104f2f74 = 0x8004efu;
}

extern "C" bool fn_0294b93c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0294b948(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0294b954(void*) { return false; }

extern "C" bool fn_0294b95c(void*) { return false; }

extern "C" bool fn_0294b964(void* p) { return true; }

extern "C" bool fn_0294b96c(void* p) { return false; }

extern "C" bool fn_0294b974(void* p) { return false; }

extern "C" bool fn_0294b97c(void*) { return true; }

extern "C" void fn_0294b984(void*) {}

extern "C" int fn_0294b994(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0294b99c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0294b9bc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0294b9c4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e128, data_1048e12c, data_1016d200, Token,
                            data_10485ed8, data_10486e88, data_1016d1f0, Token, data_10485ed0,
                            data_10486d38, data_1016d1e0);

extern "C" bool fn_0294b9d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
