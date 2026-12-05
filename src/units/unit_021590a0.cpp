#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02158e0c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02158e60(void* p) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_10030800[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02159060(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10030800;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" bool fn_021592c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021592d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021592e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021592ec(void* p) { return false; }

extern "C" bool fn_021592f4(void* p) { return false; }

extern "C" bool fn_021592fc(void* p) { return true; }

extern "C" bool fn_02159304(void* p) { return false; }

extern "C" bool fn_0215930c(void* p) { return false; }

extern "C" bool fn_02159314(void* p) { return true; }

extern "C" void* fn_02159320(void*, void*) { return 0; }

extern "C" int fn_02159328(const void*) { return 0; }

extern "C" bool fn_02159330(void* p) { return true; }

extern "C" void* fn_02159338(const void*) { return 0; }

extern "C" bool fn_02159340(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02159354(void*) {}

extern "C" void* fn_02159358(const void*, unsigned int) { return 0; }

extern "C" bool fn_02159360(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e50, data_10487e54, data_10030788, Token,
                            data_10485ed4, data_10486d3c, data_10030778, Token, data_10485ed0,
                            data_10486d38, data_10030768);

extern "C" bool fn_02159368(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
