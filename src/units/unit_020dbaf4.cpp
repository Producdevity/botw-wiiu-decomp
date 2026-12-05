#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1001b3c0[];

extern "C" void* fn_020db3fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001b3c0;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    *(unsigned char*)((char*)storage + 25) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020db474(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020db4c8(void*, void*) { return true; }

extern "C" void fn_020dba7c(void*) {}

extern "C" unsigned char data_1001b3a0[];

extern "C" unsigned char data_1001b3ac[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_020dba80(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001b3a0;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001b3ac;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_020dbd1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dbd28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dbd34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dbd40(void*) { return false; }

extern "C" bool fn_020dbd48(void*) { return false; }

extern "C" bool fn_020dbd50(void* p) { return true; }

extern "C" bool fn_020dbd58(void* p) { return false; }

extern "C" bool fn_020dbd60(void* p) { return false; }

extern "C" bool fn_020dbd68(void*) { return true; }

extern "C" void fn_020dbd70(void*) {}

extern "C" void* fn_020dbd74(void*, void*) { return 0; }

extern "C" int fn_020dbd7c(const void*) { return 0; }

extern "C" bool fn_020dbd84(void*, void*, void*) { return true; }

extern "C" void* fn_020dbd8c(const void*) { return 0; }

extern "C" bool fn_020dbd94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020dbda8(void*) {}

extern "C" void* fn_020dbdac(const void*, unsigned int) { return 0; }

extern "C" bool fn_020dbdb4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487608, data_10487604, data_1001b374, Token,
                            data_10485ed4, data_10486d3c, data_1001b364, Token, data_10485ed0,
                            data_10486d38, data_1001b354);

extern "C" bool fn_020dbdbc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
