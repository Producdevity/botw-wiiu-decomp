#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02391778(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023917cc(void* p) { return true; }

extern "C" unsigned char data_100970b4[];

extern "C" unsigned char data_100970bc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_02391960(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100970b4;
        fn_030e9ff4(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100970bc;
    }
    fn_030ea03c(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104be2f0;

extern "C" float data_104be2f4;

extern "C" float data_104be2f8;

extern "C" unsigned data_104be2fc;

extern "C" const float data_100970c8;

extern "C" const float data_100970cc;

extern "C" void fn_023919d4() {
    data_104be2f0 = 0;
    data_104be2f4 = data_100970c8;
    data_104be2f8 = data_100970cc;
    data_104be2fc = 0x8004efu;
}

extern "C" bool fn_02391a14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02391a20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02391a2c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02391a38(void* p) { return false; }

extern "C" bool fn_02391a40(void* p) { return false; }

extern "C" bool fn_02391a48(void* p) { return true; }

extern "C" bool fn_02391a50(void* p) { return false; }

extern "C" bool fn_02391a58(void* p) { return false; }

extern "C" bool fn_02391a60(void* p) { return true; }

extern "C" void* fn_02391a6c(void*, void*) { return 0; }

extern "C" int fn_02391a74(const void*) { return 0; }

extern "C" bool fn_02391a7c(void* p) { return true; }

extern "C" void* fn_02391a84(const void*) { return 0; }

extern "C" bool fn_02391a8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02391aa0(void*) {}

extern "C" void* fn_02391aa4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02391aac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a390, data_1048a394, data_1009709c, Token,
                            data_10485ed4, data_10486d3c, data_1009708c, Token, data_10485ed0,
                            data_10486d38, data_1009707c);

extern "C" bool fn_02391ab4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
