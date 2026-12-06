#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f852c[];

extern "C" void* fn_0261ce5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f852c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261cec0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0261cf14(void*, void*) { return true; }

extern "C" void fn_0261cff8(void*) {}

extern "C" bool fn_0261d228(void*) { return false; }

extern "C" bool fn_0261d230(void*) { return false; }

extern "C" bool fn_0261d238(void* p) { return true; }

extern "C" bool fn_0261d240(void* p) { return false; }

extern "C" bool fn_0261d248(void* p) { return false; }

extern "C" bool fn_0261d250(void*) { return true; }

extern "C" void fn_0261d258(void*) {}

extern "C" int fn_0261d268(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0261d270(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0261d290(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261d298(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bfe4, data_1048bfe8, data_100f84b8, Token,
                            data_10485ed8, data_10486e88, data_100f84a8, Token, data_10485ed0,
                            data_10486d38, data_100f8498);

extern "C" bool fn_0261d2a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
