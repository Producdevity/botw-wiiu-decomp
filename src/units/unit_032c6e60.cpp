#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a7900[];

extern "C" void* fn_032c69f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a7900;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032c6a64(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032c6cf0(void*, void*) { return true; }

extern "C" unsigned data_1054d26c;

extern "C" float data_1054d270;

extern "C" float data_1054d274;

extern "C" unsigned data_1054d278;

extern "C" const float data_102a78f8;

extern "C" const float data_102a78fc;

extern "C" void fn_032c6e60() {
    data_1054d26c = 0;
    data_1054d270 = data_102a78f8;
    data_1054d274 = data_102a78fc;
    data_1054d278 = 0x8004efu;
}

extern "C" bool fn_032c6ea0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032c6ee4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c6ef0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c6efc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c6f08(void*) { return false; }

extern "C" bool fn_032c6f10(void*) { return false; }

extern "C" void fn_032c6f1c(void*) {}

extern "C" bool fn_032c6f20(void* p) { return false; }

extern "C" bool fn_032c6f28(void* p) { return false; }

extern "C" bool fn_032c6f30(void*) { return true; }

extern "C" void fn_032c6f38(void*) {}

extern "C" void* fn_032c6f3c(void*, void*) { return 0; }

extern "C" int fn_032c6f44(const void*) { return 0; }

extern "C" bool fn_032c6f4c(void*, void*, void*) { return true; }

extern "C" void* fn_032c6f54(const void*) { return 0; }

extern "C" bool fn_032c6f5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c6f70(void*) {}

extern "C" void* fn_032c6f74(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c7110(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdbc, data_10492cd4, data_102a78bc, Token,
                            data_10485ed4, data_10486d3c, data_102a78ac, Token, data_10485ed0,
                            data_10486d38, data_102a789c);

extern "C" bool fn_032c7118(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
