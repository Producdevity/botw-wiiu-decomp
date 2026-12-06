#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100fa508[];

extern "C" void* fn_02628568(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100fa508;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026285d4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02628628(void*, void*) { return true; }

extern "C" void fn_02628790(void*) {}

extern "C" unsigned data_104d7720;

extern "C" float data_104d7724;

extern "C" float data_104d7728;

extern "C" unsigned data_104d772c;

extern "C" const float data_100fa500;

extern "C" const float data_100fa504;

extern "C" void fn_026288c4() {
    data_104d7720 = 0;
    data_104d7724 = data_100fa500;
    data_104d7728 = data_100fa504;
    data_104d772c = 0x8004efu;
}

extern "C" bool fn_02628904(void*) { return false; }

extern "C" bool fn_0262890c(void*) { return false; }

extern "C" bool fn_02628914(void* p) { return true; }

extern "C" bool fn_0262891c(void* p) { return false; }

extern "C" bool fn_02628924(void* p) { return false; }

extern "C" bool fn_0262892c(void*) { return true; }

extern "C" void fn_02628934(void*) {}

extern "C" int fn_02628944(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0262894c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0262896c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02628974(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c05c, data_1048c060, data_100fa4c0, Token,
                            data_10485ed8, data_10486e88, data_100fa4b0, Token, data_10485ed0,
                            data_10486d38, data_100fa4a0);

extern "C" bool fn_02628980(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
