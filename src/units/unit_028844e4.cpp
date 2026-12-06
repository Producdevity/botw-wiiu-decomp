#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1014d3a0[];

extern "C" void* fn_02883e80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1014d3a0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02883eec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02883f40(void*, void*) { return true; }

extern "C" void fn_02884378(void*) {}

extern "C" bool fn_0288470c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0288485c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02884868(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02884874(void*) { return false; }

extern "C" bool fn_0288487c(void*) { return false; }

extern "C" bool fn_02884884(void* p) { return true; }

extern "C" bool fn_0288488c(void* p) { return false; }

extern "C" bool fn_02884894(void* p) { return false; }

extern "C" bool fn_0288489c(void*) { return true; }

extern "C" void fn_028848a4(void*) {}

extern "C" int fn_02884a44(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02884a4c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02884a6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02884a74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d854, data_1048d850, data_1014d2e4, Token,
                            data_10485ed8, data_10486e88, data_1014d2d4, Token, data_10485ed0,
                            data_10486d38, data_1014d2c4);

extern "C" bool fn_02884a80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
