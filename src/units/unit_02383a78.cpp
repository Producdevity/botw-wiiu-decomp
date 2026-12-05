#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10094720[];

extern "C" void* fn_02383858(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10094720;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023838c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02383918(void*, void*) { return true; }

extern "C" void fn_02383a34(void*) {}

extern "C" unsigned char data_1009470c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02383a38(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009470c;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bd4c4;

extern "C" float data_104bd4c8;

extern "C" float data_104bd4cc;

extern "C" unsigned data_104bd4d0;

extern "C" const float data_10094718;

extern "C" const float data_1009471c;

extern "C" void fn_02383a78() {
    data_104bd4c4 = 0;
    data_104bd4c8 = data_10094718;
    data_104bd4cc = data_1009471c;
    data_104bd4d0 = 0x8004efu;
}

extern "C" bool fn_02383ab8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02383ac4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02383ad0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02383adc(void*) { return false; }

extern "C" bool fn_02383ae4(void*) { return false; }

extern "C" bool fn_02383aec(void* p) { return true; }

extern "C" bool fn_02383af4(void* p) { return false; }

extern "C" bool fn_02383afc(void* p) { return false; }

extern "C" bool fn_02383b04(void*) { return true; }

extern "C" void fn_02383b0c(void*) {}

extern "C" void* fn_02383b10(void*, void*) { return 0; }

extern "C" int fn_02383b18(const void*) { return 0; }

extern "C" bool fn_02383b20(void*, void*, void*) { return true; }

extern "C" void* fn_02383b28(const void*) { return 0; }

extern "C" bool fn_02383b30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02383b44(void*) {}

extern "C" void* fn_02383b48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02383b50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2c0, data_1048a2c4, data_100946fc, Token,
                            data_10485ed4, data_10486d3c, data_100946ec, Token, data_10485ed0,
                            data_10486d38, data_100946dc);

extern "C" bool fn_02383b58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
