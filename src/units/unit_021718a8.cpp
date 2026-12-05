#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10035454[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_02b614e0(void*);

extern "C" void* fn_02171394(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10035454;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    fn_02b614e0((char*)storage + 24);
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" bool fn_02171438(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_10035428[];

extern "C" void fn_02171868(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10035428;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" bool fn_02171ad0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02171adc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02171ae8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02171af4(void* p) { return false; }

extern "C" bool fn_02171afc(void* p) { return false; }

extern "C" bool fn_02171b04(void* p) { return true; }

extern "C" bool fn_02171b0c(void* p) { return false; }

extern "C" bool fn_02171b14(void* p) { return false; }

extern "C" bool fn_02171b1c(void* p) { return true; }

extern "C" void* fn_02171b28(void*, void*) { return 0; }

extern "C" int fn_02171b30(const void*) { return 0; }

extern "C" bool fn_02171b38(void* p) { return true; }

extern "C" void* fn_02171b40(const void*) { return 0; }

extern "C" bool fn_02171b48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02171b5c(void*) {}

extern "C" void* fn_02171b60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02171b68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488050, data_10488054, data_100353bc, Token,
                            data_10485ed4, data_10486d3c, data_100353ac, Token, data_10485ed0,
                            data_10486d38, data_1003539c);

extern "C" bool fn_02171b70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
