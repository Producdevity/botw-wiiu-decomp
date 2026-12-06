#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_025cba1c(void* p) { return true; }

extern "C" int fn_025cba24(void* p) { return 9; }

extern "C" bool fn_025cba2c(void* p) { return false; }

extern "C" bool fn_025cba38(void* p) { return false; }

extern "C" void* fn_025cba44(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ee090[];

extern "C" void* fn_025cba50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ee090;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_025cc0d0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025cc114(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025cc288(void*) { return false; }

extern "C" bool fn_025cc290(void*) { return false; }

extern "C" bool fn_025cc298(void* p) { return true; }

extern "C" bool fn_025cc2a0(void*, void*) { return true; }

extern "C" bool fn_025cc2a8(void* p) { return false; }

extern "C" bool fn_025cc2b0(void* p) { return false; }

extern "C" bool fn_025cc2b8(void*) { return true; }

extern "C" void fn_025cc2c0(void*) {}

extern "C" int fn_025cc5ac(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025cc5b4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025cc5d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025cc5dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd74, data_1048bd78, data_100ee018, Token,
                            data_10485ed8, data_10486e88, data_100ee008, Token, data_10485ed0,
                            data_10486d38, data_100edff8);

extern "C" bool fn_025cc5e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025cc6a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}
