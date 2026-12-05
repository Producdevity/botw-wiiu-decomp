#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02848bdc(void*, const void*);

extern "C" unsigned char data_100df830[];

extern "C" void* fn_0255f0b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02848bdc(storage, a);
    *(const void**)((char*)storage + 12) = data_100df830;
    *(unsigned*)((char*)storage + 80) = 0;
    *(unsigned*)((char*)storage + 84) = 0;
    return storage;
}

extern "C" void fn_02848cb0(void* object, unsigned flags);

extern "C" void fn_0255f124(void* object, unsigned flags) {
    teardown::destroy<fn_02848cb0, 0, 0>(object, flags);
}

extern "C" unsigned data_104d0c98;

extern "C" float data_104d0c9c;

extern "C" float data_104d0ca0;

extern "C" unsigned data_104d0ca4;

extern "C" const float data_100df828;

extern "C" const float data_100df82c;

extern "C" void fn_0255f3f0() {
    data_104d0c98 = 0;
    data_104d0c9c = data_100df828;
    data_104d0ca0 = data_100df82c;
    data_104d0ca4 = 0x8004efu;
}

extern "C" bool fn_0255f430(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0255f474(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0255f480(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0255f48c(void* p) { return false; }

extern "C" bool fn_0255f494(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b990, data_1048b994, data_100df7f0, Pointer,
                            data_1048a240, data_1048b98c, data_100df7e0, Pointer, data_10485ed8,
                            data_10486e88, data_100df7d0, Pointer, data_10485ed0, data_10486d38,
                            data_100df7c0);

extern "C" bool fn_0255f6f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
