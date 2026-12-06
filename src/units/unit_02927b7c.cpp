#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101678c4[];

extern "C" void* fn_029276d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101678c4;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02927738(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0292778c(void*, void*) { return true; }

extern "C" void fn_02927b74(void*) {}

extern "C" bool fn_02927bd0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02927d44(void*) { return false; }

extern "C" bool fn_02927d4c(void*) { return false; }

extern "C" bool fn_02927d54(void* p) { return true; }

extern "C" bool fn_02927d5c(void* p) { return false; }

extern "C" bool fn_02927d64(void* p) { return false; }

extern "C" bool fn_02927d6c(void*) { return true; }

extern "C" void fn_02927d74(void*) {}

extern "C" int fn_02927ed0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02927ed8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02927ef8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02927f00(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048df0c, data_1048df10, data_10167874, Token,
                            data_10485ed8, data_10486e88, data_10167864, Token, data_10485ed0,
                            data_10486d38, data_10167854);

extern "C" bool fn_02927f0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
