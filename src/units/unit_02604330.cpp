#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f4bd4[];

extern "C" void* fn_02604238(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f4bd4;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260429c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026042f0(void*, void*) { return true; }

extern "C" void fn_02604328(void*) {}

extern "C" unsigned data_104d60d4;

extern "C" float data_104d60d8;

extern "C" float data_104d60dc;

extern "C" unsigned data_104d60e0;

extern "C" const float data_100f4bcc;

extern "C" const float data_100f4bd0;

extern "C" void fn_02604330() {
    data_104d60d4 = 0;
    data_104d60d8 = data_100f4bcc;
    data_104d60dc = data_100f4bd0;
    data_104d60e0 = 0x8004efu;
}

extern "C" bool fn_02604370(void*) { return false; }

extern "C" bool fn_02604378(void*) { return false; }

extern "C" bool fn_02604380(void* p) { return true; }

extern "C" bool fn_02604388(void* p) { return false; }

extern "C" bool fn_02604390(void* p) { return false; }

extern "C" bool fn_02604398(void*) { return true; }

extern "C" void fn_026043a0(void*) {}

extern "C" int fn_026043b0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026043b8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026043d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026043e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bee4, data_1048bee8, data_100f4ba4, Token,
                            data_10485ed8, data_10486e88, data_100f4b94, Token, data_10485ed0,
                            data_10486d38, data_100f4b84);

extern "C" bool fn_026043ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
