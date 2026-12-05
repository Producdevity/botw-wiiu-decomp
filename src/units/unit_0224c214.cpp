#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10060ea0;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

struct Vector3;

extern "C" Vector3* fn_03793f2c(Vector3*);

extern "C" void* fn_0224b830(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_10060ea0;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(24);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
    }
    fn_03793f2c((Vector3*)((char*)storage + 40));
    if (!((char*)storage + 52))
        fn_0308e578(36);
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0224b8e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0224b934(void* p) { return true; }

extern "C" bool fn_0224c288(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0224c2cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224c2d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0224c2e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224c2f0(void* p) { return false; }

extern "C" bool fn_0224c2f8(void* p) { return false; }

extern "C" bool fn_0224c300(void* p) { return true; }

extern "C" bool fn_0224c308(void* p) { return false; }

extern "C" bool fn_0224c310(void* p) { return false; }

extern "C" bool fn_0224c318(void* p) { return true; }

extern "C" void* fn_0224c324(void*, void*) { return 0; }

extern "C" int fn_0224c32c(const void*) { return 0; }

extern "C" bool fn_0224c334(void* p) { return true; }

extern "C" void* fn_0224c33c(const void*) { return 0; }

extern "C" bool fn_0224c344(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224c358(void*) {}

extern "C" void* fn_0224c35c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224c4f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fe8, data_10488fe4, data_10060e14, Token,
                            data_10485ed4, data_10486d3c, data_10060e04, Token, data_10485ed0,
                            data_10486d38, data_10060df4);

extern "C" bool fn_0224c4fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
