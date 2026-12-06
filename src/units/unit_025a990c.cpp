#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ea96c[];

extern "C" void* fn_025a92bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ea96c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025a9328(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025a937c(void*, void*) { return true; }

extern "C" void fn_025a97a0(void*) {}

extern "C" unsigned data_104d3a58;

extern "C" float data_104d3a5c;

extern "C" float data_104d3a60;

extern "C" unsigned data_104d3a64;

extern "C" const float data_100ea964;

extern "C" const float data_100ea968;

extern "C" void fn_025a990c() {
    data_104d3a58 = 0;
    data_104d3a5c = data_100ea964;
    data_104d3a60 = data_100ea968;
    data_104d3a64 = 0x8004efu;
}

extern "C" bool fn_025a994c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_025a9990(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025a9b04(void*) { return false; }

extern "C" bool fn_025a9b0c(void*) { return false; }

extern "C" bool fn_025a9b14(void* p) { return true; }

extern "C" bool fn_025a9b1c(void* p) { return false; }

extern "C" bool fn_025a9b24(void* p) { return false; }

extern "C" bool fn_025a9b2c(void*) { return true; }

extern "C" void fn_025a9b34(void*) {}

extern "C" int fn_025a9e20(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025a9e28(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025a9e48(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025a9e50(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bcb8, data_1048bcbc, data_100ea910, Token,
                            data_10485ed8, data_10486e88, data_100ea900, Token, data_10485ed0,
                            data_10486d38, data_100ea8f0);

extern "C" bool fn_025a9e5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
