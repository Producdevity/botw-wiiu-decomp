#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021d3c1c(void* p) { return true; }

extern "C" unsigned char data_10046bdc[];

extern "C" unsigned char data_10046be4[];

extern "C" unsigned char data_10046bec[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_021d3ecc(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10046be4;
            key.string = (const char*)data_10046bdc;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046bec;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_021d405c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d4068(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d4074(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d4080(void* p) { return false; }

extern "C" bool fn_021d4088(void* p) { return false; }

extern "C" bool fn_021d4090(void* p) { return true; }

extern "C" bool fn_021d4098(void* p) { return false; }

extern "C" bool fn_021d40a0(void* p) { return false; }

extern "C" bool fn_021d40a8(void* p) { return true; }

extern "C" void* fn_021d40b4(void*, void*) { return 0; }

extern "C" int fn_021d40bc(const void*) { return 0; }

extern "C" bool fn_021d40c4(void* p) { return true; }

extern "C" void* fn_021d40cc(const void*) { return 0; }

extern "C" bool fn_021d40d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d40e8(void*) {}

extern "C" void* fn_021d40ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d40f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048864c, data_10488650, data_10046ba4, Token,
                            data_10485ed4, data_10486d3c, data_10046b6c, Token, data_10485ed0,
                            data_10486d38, data_10046b5c);

extern "C" bool fn_021d40fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
