#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244959c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_024495f0(void*, void*) { return true; }

extern "C" void fn_024497ec(void*) {}

extern "C" bool fn_02449958(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0244999c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024499a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024499b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024499c0(void*) { return false; }

extern "C" bool fn_024499c8(void*) { return false; }

extern "C" bool fn_024499d0(void* p) { return true; }

extern "C" bool fn_024499d8(void* p) { return false; }

extern "C" bool fn_024499e0(void* p) { return false; }

extern "C" bool fn_024499e8(void*) { return true; }

extern "C" void fn_024499f0(void*) {}

extern "C" void* fn_024499f4(void*, void*) { return 0; }

extern "C" int fn_024499fc(const void*) { return 0; }

extern "C" bool fn_02449a04(void*, void*, void*) { return true; }

extern "C" void* fn_02449a0c(const void*) { return 0; }

extern "C" bool fn_02449a14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02449a28(void*) {}

extern "C" void* fn_02449a2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02449bc4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae1c, data_1048ae20, data_100b7970, Token,
                            data_10485ed4, data_10486d3c, data_100b7960, Token, data_10485ed0,
                            data_10486d38, data_100b7950);

extern "C" bool fn_02449bcc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b7ac4[];

extern "C" void* fn_02449c88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b7ac4;
    return storage;
}

extern "C" void fn_02449cec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02449d40(void*, void*) { return true; }

extern "C" void fn_02449dbc(void*) {}

extern "C" bool fn_02449e18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02449e24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02449e30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02449e3c(void*) { return false; }

extern "C" bool fn_02449e44(void*) { return false; }

extern "C" bool fn_02449e4c(void* p) { return true; }

extern "C" bool fn_02449e54(void* p) { return false; }

extern "C" bool fn_02449e5c(void* p) { return false; }

extern "C" bool fn_02449e64(void*) { return true; }

extern "C" void fn_02449e6c(void*) {}

extern "C" void* fn_02449e70(void*, void*) { return 0; }

extern "C" int fn_02449e78(const void*) { return 0; }

extern "C" bool fn_02449e80(void*, void*, void*) { return true; }

extern "C" void* fn_02449e88(const void*) { return 0; }

extern "C" bool fn_02449e90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02449ea4(void*) {}

extern "C" void* fn_02449ea8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02449eb0(void*, const void*) { return true; }
