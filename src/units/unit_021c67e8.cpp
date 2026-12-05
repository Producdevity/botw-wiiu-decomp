#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" int data_10043f84;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021c59e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10043f84;
    void* member = (char*)storage + 16;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c5a78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021c5afc(void* p) { return true; }

extern "C" bool fn_021c5c74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c5c80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c5c8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c5c98(void* p) { return false; }

extern "C" bool fn_021c5ca0(void* p) { return false; }

extern "C" bool fn_021c5cb0(void* p) { return false; }

extern "C" bool fn_021c5cb8(void* p) { return false; }

extern "C" bool fn_021c5cc0(void* p) { return true; }

extern "C" void* fn_021c5ccc(void*, void*) { return 0; }

extern "C" int fn_021c5cd4(const void*) { return 0; }

extern "C" bool fn_021c5cdc(void* p) { return true; }

extern "C" void* fn_021c5ce4(const void*) { return 0; }

extern "C" bool fn_021c5cec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c5d00(void*) {}

extern "C" void* fn_021c5d04(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c5ec0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885a8, data_104885ac, data_10043f68, Token,
                            data_10485ed4, data_10486d3c, data_10043f58, Token, data_10485ed0,
                            data_10486d38, data_10043f48);

extern "C" bool fn_021c5ec8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int data_100440c0;

extern "C" void* fn_021c5f84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100440c0;
    void* member = (char*)storage + 16;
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

extern "C" void fn_021c6018(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021c609c(void* p) { return true; }

extern "C" bool fn_021c6214(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c6220(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c622c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c6238(void* p) { return false; }

extern "C" bool fn_021c6240(void* p) { return false; }

extern "C" bool fn_021c6250(void* p) { return false; }

extern "C" bool fn_021c6258(void* p) { return false; }

extern "C" bool fn_021c6260(void* p) { return true; }

extern "C" void* fn_021c626c(void*, void*) { return 0; }

extern "C" int fn_021c6274(const void*) { return 0; }

extern "C" bool fn_021c627c(void* p) { return true; }

extern "C" void* fn_021c6284(const void*) { return 0; }

extern "C" bool fn_021c628c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c62a0(void*) {}

extern "C" void* fn_021c62a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c6460(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10044200[];

extern "C" void* fn_021c6524(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10044200;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_021c6590(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" int fn_02e17fa8(void*);

extern "C" int fn_02e18f44(void*);

extern "C" void fn_02e18f54(void*, void*);

extern "C" s32 fn_021c65e4(void) {
    s32 current;
    s32 result;

    result = 0;
    current = fn_02e17fa8(0);
    if (current > fn_02e18f44(0)) {
        fn_02e18f54((void*)current, 0);
        result = 1;
    }
    return result;
}

extern "C" bool fn_021c6678(void*, void*) { return true; }

extern "C" unsigned data_104a9a14;

extern "C" float data_104a9a18;

extern "C" float data_104a9a1c;

extern "C" unsigned data_104a9a20;

extern "C" const float data_100441f8;

extern "C" const float data_100441fc;

extern "C" void fn_021c67e8() {
    data_104a9a14 = 0;
    data_104a9a18 = data_100441f8;
    data_104a9a1c = data_100441fc;
    data_104a9a20 = 0x8004efu;
}

extern "C" bool fn_021c6828(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c686c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c6878(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c6884(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c6890(void*) { return false; }

extern "C" bool fn_021c6898(void*) { return false; }

extern "C" void fn_021c68a4(void*) {}

extern "C" bool fn_021c68a8(void* p) { return false; }

extern "C" bool fn_021c68b0(void* p) { return false; }

extern "C" bool fn_021c68b8(void*) { return true; }

extern "C" void fn_021c68c0(void*) {}

extern "C" void* fn_021c68c4(void*, void*) { return 0; }

extern "C" int fn_021c68cc(const void*) { return 0; }

extern "C" bool fn_021c68d4(void*, void*, void*) { return true; }

extern "C" void* fn_021c68dc(const void*) { return 0; }

extern "C" bool fn_021c68e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c68f8(void*) {}

extern "C" void* fn_021c68fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c6a98(void*, const void*) { return true; }
