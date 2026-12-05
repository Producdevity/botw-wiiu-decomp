#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1001bb30[];

extern "C" void* fn_020dd4d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1001bb30;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" unsigned char data_1001bb14[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_020dd5f4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001bb14;
    }
    fn_030ea0cc(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049e56c;

extern "C" float data_1049e570;

extern "C" float data_1049e574;

extern "C" unsigned data_1049e578;

extern "C" const float data_1001bb28;

extern "C" const float data_1001bb2c;

extern "C" void fn_020dd634() {
    data_1049e56c = 0;
    data_1049e570 = data_1001bb28;
    data_1049e574 = data_1001bb2c;
    data_1049e578 = 0x8004efu;
}

extern "C" bool fn_020dd674(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dd680(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dd68c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dd698(void*) { return false; }

extern "C" bool fn_020dd6a0(void*) { return false; }

extern "C" bool fn_020dd6a8(void* p) { return true; }

extern "C" bool fn_020dd6b0(void*, void*) { return true; }

extern "C" void fn_020dd6bc(void*) {}

extern "C" bool fn_020dd6c0(void* p) { return false; }

extern "C" bool fn_020dd6c8(void* p) { return false; }

extern "C" bool fn_020dd6d0(void*) { return true; }

extern "C" void fn_020dd6d8(void*) {}

extern "C" void* fn_020dd6dc(void*, void*) { return 0; }

extern "C" int fn_020dd6e4(const void*) { return 0; }

extern "C" bool fn_020dd6ec(void*, void*, void*) { return true; }

extern "C" void* fn_020dd6f4(const void*) { return 0; }

extern "C" bool fn_020dd6fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020dd710(void*) {}

extern "C" void* fn_020dd714(const void*, unsigned int) { return 0; }

extern "C" bool fn_020dd71c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048762c, data_10487630, data_1001bae4, Token,
                            data_10485ed4, data_10486d3c, data_1001bad4, Token, data_10485ed0,
                            data_10486d38, data_1001bac4);

extern "C" bool fn_020dd724(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
