#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10071ee0[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022a8f84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10071ee0;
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

extern "C" void fn_022a9020(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022a9074(void* p) { return true; }

namespace {
struct Registry {
    char padding_0[0x10];
    char table[8];
    void** key;
};
} // namespace

extern "C" void* fn_0307cd30(void*, void*);

extern "C" void fn_0307cda0(void*);

extern "C" void fn_030ea2e0(void*);

extern "C" void* fn_030747f8(void*);

extern "C" void fn_0307cd5c(void*, void*);

namespace {
inline void* find_entry(char* table, void** key) { return fn_0307cd30(table, *key); }
} // namespace

extern "C" void fn_022a907c(void* object) {
    Registry* registry = (Registry*)object;
    void* entry = find_entry(registry->table, registry->key);
    if (entry == 0) {
        fn_0307cda0(registry->table);
        fn_030ea2e0(object);
        return;
    }
    fn_030747f8(entry);
    fn_0307cd5c(registry->table, *registry->key);
}

extern "C" bool fn_022a9500(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022a9544(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a9550(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a955c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a9568(void* p) { return false; }

extern "C" bool fn_022a9570(void* p) { return false; }

extern "C" bool fn_022a9578(void* p) { return true; }

extern "C" bool fn_022a9580(void* p) { return false; }

extern "C" bool fn_022a9588(void* p) { return false; }

extern "C" bool fn_022a9590(void* p) { return true; }

extern "C" void* fn_022a959c(void*, void*) { return 0; }

extern "C" int fn_022a95a4(const void*) { return 0; }

extern "C" bool fn_022a95ac(void* p) { return true; }

extern "C" void* fn_022a95b4(const void*) { return 0; }

extern "C" bool fn_022a95bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a95d0(void*) {}

extern "C" void* fn_022a95d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a976c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489678, data_1048967c, data_10071ea8, Token,
                            data_10485ed4, data_10486d3c, data_10071e98, Token, data_10485ed0,
                            data_10486d38, data_10071e88);

extern "C" bool fn_022a9774(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
