#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f0bf0[];

extern "C" void* fn_025e27a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f0bf0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025e2818(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025e286c(void*, void*) { return true; }

extern "C" void fn_025e29fc(void*) {}

extern "C" bool fn_025e2bd8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025e2d28(void*) { return false; }

extern "C" bool fn_025e2d30(void*) { return false; }

extern "C" bool fn_025e2d38(void* p) { return true; }

extern "C" bool fn_025e2d40(void* p) { return false; }

extern "C" bool fn_025e2d48(void* p) { return false; }

extern "C" bool fn_025e2d50(void*) { return true; }

extern "C" void fn_025e2d58(void*) {}

extern "C" int fn_025e2ef8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025e2f00(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025e2f20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025e2f28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be04, data_1048be08, data_100f0b98, Token,
                            data_10485ed8, data_10486e88, data_100f0b88, Token, data_10485ed0,
                            data_10486d38, data_100f0b78);

extern "C" bool fn_025e2f34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
