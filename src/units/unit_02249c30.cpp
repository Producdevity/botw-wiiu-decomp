#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10060ad8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0224a1a4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02249888(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0224a1a4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10060ad8;
    *(int*)((char*)storage + 92) = 0;
    void* field = (char*)storage + 92;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_0224a294(void* object, unsigned flags);

extern "C" void fn_02249928(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0224a294, 0, 0>(object, release_flags);
}

extern "C" bool fn_02249e58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02249e64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02249e70(void* p) { return false; }

extern "C" bool fn_02249e78(void* p) { return false; }

extern "C" bool fn_02249e80(void* p) { return true; }

extern "C" bool fn_02249e88(void* p) { return false; }

extern "C" bool fn_02249e90(void* p) { return false; }

extern "C" bool fn_02249e98(void* p) { return true; }

extern "C" void* fn_02249ea4(void*, void*) { return 0; }

extern "C" int fn_02249eac(const void*) { return 0; }

extern "C" bool fn_02249eb4(void* p) { return true; }

extern "C" void* fn_02249ebc(const void*) { return 0; }

extern "C" bool fn_02249ec4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02249ed8(void*) {}

extern "C" void* fn_02249edc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224a094(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488fdc, data_10488fe0, data_10060a64, Pointer,
                            data_10488fd4, data_10488fd8, data_10060a54, Pointer, data_10485ed4,
                            data_10486d3c, data_10060a34, Pointer, data_10485ed0, data_10486d38,
                            data_10060a24);

extern "C" bool fn_0224a0a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
