#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02550308(void*, const void*);

extern "C" unsigned char data_10167de4[];

extern "C" void* fn_02929074(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02550308(storage, a);
    *(const void**)((char*)storage + 12) = data_10167de4;
    *(unsigned*)((char*)storage + 136) = 0;
    return storage;
}

extern "C" void fn_02550514(void* object, unsigned flags);

extern "C" void fn_029290e0(void* object, unsigned flags) {
    teardown::destroy<fn_02550514, 0, 0>(object, flags);
}

extern "C" unsigned data_104f2028;

extern "C" float data_104f202c;

extern "C" float data_104f2030;

extern "C" unsigned data_104f2034;

extern "C" const float data_10167ddc;

extern "C" const float data_10167de0;

extern "C" void fn_029294d4() {
    data_104f2028 = 0;
    data_104f202c = data_10167ddc;
    data_104f2030 = data_10167de0;
    data_104f2034 = 0x8004efu;
}

extern "C" bool fn_02929514(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02929558(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029296cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029296d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029296e4(void*) { return false; }

extern "C" bool fn_029296ec(void*) { return false; }

extern "C" bool fn_029296f4(void* p) { return true; }

extern "C" bool fn_029296fc(void* p) { return false; }

extern "C" bool fn_02929704(void*) { return true; }

extern "C" void fn_0292970c(void*) {}

extern "C" int fn_029299f8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02929a00(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02929a20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02929a28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02929a34(void* p) { return (char*)p + 40; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048df24, data_1048df28, data_10167d98, Pointer,
                            data_1048b3b8, data_1048b3bc, data_10167d88, Pointer, data_10485ed8,
                            data_10486e88, data_10167d78, Pointer, data_10485ed0, data_10486d38,
                            data_10167d68);

extern "C" bool fn_02929a3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
