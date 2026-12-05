#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02b1b0a0(void* object);

extern "C" bool fn_02132984(void* self) {
    if (**(char**)((char*)self + 32) != 0) {
        if (!fn_02b1b0a0((char*)self + 168))
            return false;
    }
    return true;
}

extern "C" bool fn_02133bc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02133bcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02133bd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02133be4(void* p) { return false; }

extern "C" bool fn_02133bec(void* p) { return true; }

extern "C" bool fn_02133bf4(void* p) { return false; }

extern "C" bool fn_02133bfc(void* p) { return false; }

extern "C" void* fn_02133c08(void*, void*) { return 0; }

extern "C" int fn_02133c10(const void*) { return 0; }

extern "C" bool fn_02133c18(void* p) { return true; }

extern "C" void* fn_02133c20(const void*) { return 0; }

extern "C" bool fn_02133c28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02133c3c(void*) {}

extern "C" void* fn_02133c40(const void*, unsigned int) { return 0; }

extern "C" bool fn_02133c48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487b60, data_10487b64, data_100293e0, Token,
                            data_10485ed4, data_10486d3c, data_100293c0, Token, data_10485ed0,
                            data_10486d38, data_100293b0);

extern "C" bool fn_02133c50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
