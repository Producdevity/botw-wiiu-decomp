#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10057bec[];

extern "C" void* fn_02219b0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10057bec;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02219b78(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02219bcc(void*, void*) { return true; }

extern "C" void fn_02219bd4(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned char data_10057bd8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02219c94(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10057bd8;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104ad3b8;

extern "C" float data_104ad3bc;

extern "C" float data_104ad3c0;

extern "C" unsigned data_104ad3c4;

extern "C" const float data_10057be4;

extern "C" const float data_10057be8;

extern "C" void fn_02219cd4() {
    data_104ad3b8 = 0;
    data_104ad3bc = data_10057be4;
    data_104ad3c0 = data_10057be8;
    data_104ad3c4 = 0x8004efu;
}

extern "C" bool fn_02219d14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02219d20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02219d2c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02219d38(void*) { return false; }

extern "C" bool fn_02219d40(void*) { return false; }

extern "C" bool fn_02219d48(void* p) { return true; }

extern "C" bool fn_02219d50(void* p) { return false; }

extern "C" bool fn_02219d58(void* p) { return false; }

extern "C" bool fn_02219d60(void*) { return true; }

extern "C" void fn_02219d68(void*) {}

extern "C" void* fn_02219d6c(void*, void*) { return 0; }

extern "C" int fn_02219d74(const void*) { return 0; }

extern "C" bool fn_02219d7c(void*, void*, void*) { return true; }

extern "C" void* fn_02219d84(const void*) { return 0; }

extern "C" bool fn_02219d8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02219da0(void*) {}

extern "C" void* fn_02219da4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02219dac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d00, data_10488d04, data_10057bb8, Token,
                            data_10485ed4, data_10486d3c, data_10057ba8, Token, data_10485ed0,
                            data_10486d38, data_10057b98);

extern "C" bool fn_02219db4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
