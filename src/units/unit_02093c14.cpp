#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10012878[];

extern "C" void* fn_02093a58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10012878;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02093ac4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02093b18(void*, void*) { return true; }

extern "C" void fn_02093bd0(void*) {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_10012860[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02093bd4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10012860;
    }
    fn_030ea03c(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049cd34;

extern "C" float data_1049cd38;

extern "C" float data_1049cd3c;

extern "C" unsigned data_1049cd40;

extern "C" const float data_10012870;

extern "C" const float data_10012874;

extern "C" void fn_02093c14() {
    data_1049cd34 = 0;
    data_1049cd38 = data_10012870;
    data_1049cd3c = data_10012874;
    data_1049cd40 = 0x8004efu;
}

extern "C" bool fn_02093c54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02093c60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02093c6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02093c78(void*) { return false; }

extern "C" bool fn_02093c80(void*) { return false; }

extern "C" bool fn_02093c88(void* p) { return true; }

extern "C" bool fn_02093c90(void* p) { return false; }

extern "C" bool fn_02093c98(void* p) { return false; }

extern "C" bool fn_02093ca0(void*) { return true; }

extern "C" void fn_02093ca8(void*) {}

extern "C" void* fn_02093cac(void*, void*) { return 0; }

extern "C" int fn_02093cb4(const void*) { return 0; }

extern "C" bool fn_02093cbc(void*, void*, void*) { return true; }

extern "C" void* fn_02093cc4(const void*) { return 0; }

extern "C" bool fn_02093ccc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02093ce0(void*) {}

extern "C" void* fn_02093ce4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02093cec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104871c8, data_104871cc, data_10012844, Token,
                            data_10485ed4, data_10486d3c, data_10012834, Token, data_10485ed0,
                            data_10486d38, data_10012824);

extern "C" bool fn_02093cf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
