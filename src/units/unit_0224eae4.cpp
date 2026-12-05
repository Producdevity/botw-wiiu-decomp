#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0224e864(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0224e8b8(void* p) { return true; }

extern "C" unsigned char data_100614bc[];

extern "C" unsigned char data_100614c8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_0224ea70(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100614bc;
        fn_030e9ff4(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100614c8;
    }
    fn_030ea03c(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104af92c;

extern "C" float data_104af930;

extern "C" float data_104af934;

extern "C" unsigned data_104af938;

extern "C" const float data_100614d4;

extern "C" const float data_100614d8;

extern "C" void fn_0224eae4() {
    data_104af92c = 0;
    data_104af930 = data_100614d4;
    data_104af934 = data_100614d8;
    data_104af938 = 0x8004efu;
}

extern "C" bool fn_0224eb24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224eb30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0224eb3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224eb48(void* p) { return false; }

extern "C" bool fn_0224eb50(void* p) { return false; }

extern "C" bool fn_0224eb58(void* p) { return true; }

extern "C" bool fn_0224eb60(void* p) { return false; }

extern "C" bool fn_0224eb68(void* p) { return false; }

extern "C" bool fn_0224eb70(void* p) { return true; }

extern "C" void* fn_0224eb7c(void*, void*) { return 0; }

extern "C" int fn_0224eb84(const void*) { return 0; }

extern "C" bool fn_0224eb8c(void* p) { return true; }

extern "C" void* fn_0224eb94(const void*) { return 0; }

extern "C" bool fn_0224eb9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224ebb0(void*) {}

extern "C" void* fn_0224ebb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224ebbc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488ff0, data_10488fec, data_10061498, Token,
                            data_10485ed4, data_10486d3c, data_10061488, Token, data_10485ed0,
                            data_10486d38, data_10061478);

extern "C" bool fn_0224ebc4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
