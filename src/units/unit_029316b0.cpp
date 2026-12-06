#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10169430[];

extern "C" void* fn_02930b70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10169430;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02930bdc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02930c30(void*, void*) { return true; }

extern "C" void fn_02930f08(void*) {}

extern "C" bool fn_029310d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0293111c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" int fn_02931290(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

extern "C" bool fn_0293129c(void*) { return false; }

extern "C" bool fn_029312a4(void*) { return false; }

extern "C" bool fn_029312ac(void* p) { return true; }

extern "C" bool fn_029312b4(void* p) { return false; }

extern "C" bool fn_029312bc(void* p) { return false; }

extern "C" bool fn_029312c4(void*) { return true; }

extern "C" void fn_029312cc(void*) {}

extern "C" int fn_029315b8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029315c0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029315e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029315e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048df90, data_1048df94, data_101693ec, Token,
                            data_10485ed8, data_10486e88, data_101693dc, Token, data_10485ed0,
                            data_10486d38, data_101693cc);

extern "C" bool fn_029315f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
