#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022a86d0(void*) { return true; }

extern "C" unsigned char data_10071d88[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022a86d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10071d88;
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

extern "C" void fn_022a8774(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022a87c8(void* p) { return true; }

extern "C" void* fn_0307cd30(void* list, void* key);

extern "C" void fn_03074cc0(void* entry);

extern "C" void fn_0307cd5c(void* list, void* key);

extern "C" void fn_0307cda0(void* list);

extern "C" void fn_030ea2e0(void* object);

namespace {
struct KeyedListOwner {
    char unknown_0[0x10];
    char list_10[1];
    char unknown_11[7];
    void** key_18;
};
} // namespace

extern "C" void fn_022a87d0(void* object) {
    void* entry = fn_0307cd30(static_cast<KeyedListOwner*>(object)->list_10,
                              *static_cast<KeyedListOwner*>(object)->key_18);
    if (entry != 0) {
        fn_03074cc0(entry);
        fn_0307cd5c(static_cast<KeyedListOwner*>(object)->list_10,
                    *static_cast<KeyedListOwner*>(object)->key_18);
        return;
    }
    fn_0307cda0(static_cast<KeyedListOwner*>(object)->list_10);
    fn_030ea2e0(object);
}

extern "C" bool fn_022a8c54(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022a8c98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a8ca4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a8cb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a8cbc(void* p) { return false; }

extern "C" bool fn_022a8cc4(void* p) { return false; }

extern "C" bool fn_022a8ccc(void* p) { return true; }

extern "C" bool fn_022a8cd4(void* p) { return false; }

extern "C" bool fn_022a8cdc(void* p) { return false; }

extern "C" bool fn_022a8ce4(void* p) { return true; }

extern "C" void* fn_022a8cf0(void*, void*) { return 0; }

extern "C" int fn_022a8cf8(const void*) { return 0; }

extern "C" bool fn_022a8d00(void* p) { return true; }

extern "C" void* fn_022a8d08(const void*) { return 0; }

extern "C" bool fn_022a8d10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a8d24(void*) {}

extern "C" void* fn_022a8d28(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a8ec0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489670, data_10489674, data_10071d50, Token,
                            data_10485ed4, data_10486d3c, data_10071d40, Token, data_10485ed0,
                            data_10486d38, data_10071d30);

extern "C" bool fn_022a8ec8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
