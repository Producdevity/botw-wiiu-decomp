#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028da110(void* p) { return true; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028da320(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_028da54c() { return 1; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028dcb78(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_028dcba4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028dcbe8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028dcd5c(void* p) { return false; }

extern "C" bool fn_028dcd64(void* p) { return false; }

extern "C" bool fn_028dcd6c(void* p) { return true; }

extern "C" bool fn_028dcd74(void* p) { return false; }

extern "C" bool fn_028dcd7c(void* p) { return false; }

extern "C" bool fn_028dcd84(void* p) { return true; }

extern "C" int fn_028dd078(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028dd080(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028dd0a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028dd0a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d350, data_1048d354, data_1015a0e4, Token,
                            data_10485ed8, data_10486e88, data_1015a0d4, Token, data_10485ed0,
                            data_10486d38, data_1015a0c4);

extern "C" bool fn_028dd0b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
