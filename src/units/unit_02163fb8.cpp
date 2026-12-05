#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10032dd0[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02163a88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10032dd0;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02163b24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_02163b78() { return 1; }

extern "C" bool fn_021641e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02164224(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02164230(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216423c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02164248(void* p) { return false; }

extern "C" bool fn_02164250(void* p) { return false; }

extern "C" bool fn_02164258(void* p) { return true; }

extern "C" bool fn_02164260(void* p) { return false; }

extern "C" bool fn_02164268(void* p) { return false; }

extern "C" bool fn_02164270(void* p) { return true; }

extern "C" void* fn_0216427c(void*, void*) { return 0; }

extern "C" int fn_02164284(const void*) { return 0; }

extern "C" bool fn_0216428c(void* p) { return true; }

extern "C" void* fn_02164294(const void*) { return 0; }

extern "C" bool fn_0216429c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021642b0(void*) {}

extern "C" void* fn_021642b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021645fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f30, data_10487f34, data_10032d80, Token,
                            data_10485ed4, data_10486d3c, data_10032d70, Token, data_10485ed0,
                            data_10486d38, data_10032d60);

extern "C" bool fn_02164604(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
