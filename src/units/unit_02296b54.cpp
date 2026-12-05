#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1006da10[];

extern "C" void* fn_02296790(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1006da10;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02296800(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02296acc(void* p) { return true; }

extern "C" void fn_02296ad4() {}

extern "C" void fn_02296ad8(void*) {}

extern "C" void fn_02296adc(void* object) {}

extern "C" unsigned char data_1006d9e8[];

extern "C" unsigned char data_1006d9f8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02296ae0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006d9e8;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006d9f8;
    }
    fn_030e9b44(self, (char*)self + 20, &key);
}

extern "C" bool fn_02296ba8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02296bb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02296bc0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02296bcc(void* p) { return false; }

extern "C" bool fn_02296bd4(void* p) { return false; }

extern "C" bool fn_02296bdc(void* p) { return true; }

extern "C" bool fn_02296be4(void* p) { return false; }

extern "C" bool fn_02296bec(void* p) { return false; }

extern "C" bool fn_02296bf4(void* p) { return true; }

extern "C" void* fn_02296c00(void*, void*) { return 0; }

extern "C" int fn_02296c08(const void*) { return 0; }

extern "C" bool fn_02296c10(void* p) { return true; }

extern "C" void* fn_02296c18(const void*) { return 0; }

extern "C" bool fn_02296c20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02296c34(void*) {}

extern "C" void* fn_02296c38(const void*, unsigned int) { return 0; }

extern "C" bool fn_02296c40(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104894e0, data_104894e4, data_1006d9d4, Token,
                            data_10485ed4, data_10486d3c, data_1006d9c4, Token, data_10485ed0,
                            data_10486d38, data_1006d9b4);

extern "C" bool fn_02296c48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
