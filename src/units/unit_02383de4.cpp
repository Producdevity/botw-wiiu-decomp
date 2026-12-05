#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009488c[];

extern "C" void* fn_02383c14(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009488c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02383c80(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02383cd4(void*, void*) { return true; }

extern "C" unsigned char data_10094870[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02383da4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10094870;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bd4d4;

extern "C" float data_104bd4d8;

extern "C" float data_104bd4dc;

extern "C" unsigned data_104bd4e0;

extern "C" const float data_10094884;

extern "C" const float data_10094888;

extern "C" void fn_02383de4() {
    data_104bd4d4 = 0;
    data_104bd4d8 = data_10094884;
    data_104bd4dc = data_10094888;
    data_104bd4e0 = 0x8004efu;
}

extern "C" bool fn_02383e24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02383e30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02383e3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02383e48(void*) { return false; }

extern "C" bool fn_02383e50(void*) { return false; }

extern "C" bool fn_02383e58(void* p) { return true; }

extern "C" bool fn_02383e60(void* p) { return false; }

extern "C" bool fn_02383e68(void* p) { return false; }

extern "C" bool fn_02383e70(void*) { return true; }

extern "C" void fn_02383e78(void*) {}

extern "C" void* fn_02383e7c(void*, void*) { return 0; }

extern "C" int fn_02383e84(const void*) { return 0; }

extern "C" bool fn_02383e8c(void*, void*, void*) { return true; }

extern "C" void* fn_02383e94(const void*) { return 0; }

extern "C" bool fn_02383e9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02383eb0(void*) {}

extern "C" void* fn_02383eb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02383ebc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2c8, data_1048a2cc, data_10094840, Token,
                            data_10485ed4, data_10486d3c, data_10094830, Token, data_10485ed0,
                            data_10486d38, data_10094820);

extern "C" bool fn_02383ec4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
