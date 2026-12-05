#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" bool fn_0311a178(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311a184(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311a190(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0311a19c(void* p) { return false; }

extern "C" bool fn_0311a1a4(void* p) { return false; }

extern "C" bool fn_0311a1ac(void* p) { return true; }

extern "C" bool fn_0311a1b4(void* p) { return false; }

extern "C" bool fn_0311a1bc(void* p) { return false; }

extern "C" bool fn_0311a1c4(void* p) { return true; }

extern "C" void* fn_0311a1d0(void*, void*) { return 0; }

extern "C" int fn_0311a1d8(const void*) { return 0; }

extern "C" bool fn_0311a1e0(void* p) { return true; }

extern "C" void* fn_0311a1e8(const void*) { return 0; }

extern "C" bool fn_0311a1f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311a204(void*) {}

extern "C" void* fn_0311a208(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311a3c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490114, data_104925f4, data_102828a0, Token,
                            data_10485ed4, data_10486d3c, data_10282890, Token, data_10485ed0,
                            data_10486d38, data_10282880);

extern "C" bool fn_0311a3c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0311a484(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_10282a0c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0311a4d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10282a0c;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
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

extern "C" void fn_0311a578(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0311a5cc(void* p) { return true; }

extern "C" void fn_0311a5d4(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned data_1054b1bc;

extern "C" float data_1054b1c0;

extern "C" float data_1054b1c4;

extern "C" unsigned data_1054b1c8;

extern "C" const float data_10282a04;

extern "C" const float data_10282a08;

extern "C" void fn_0311a8d8() {
    data_1054b1bc = 0;
    data_1054b1c0 = data_10282a04;
    data_1054b1c4 = data_10282a08;
    data_1054b1c8 = 0x8004efu;
}

extern "C" bool fn_0311a918(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0311a95c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311a968(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311a974(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0311a980(void* p) { return false; }

extern "C" bool fn_0311a988(void* p) { return false; }

extern "C" bool fn_0311a990(void* p) { return true; }

extern "C" bool fn_0311a998(void* p) { return false; }

extern "C" bool fn_0311a9a0(void* p) { return false; }

extern "C" bool fn_0311a9a8(void* p) { return true; }

extern "C" void* fn_0311a9b4(void*, void*) { return 0; }

extern "C" int fn_0311a9bc(const void*) { return 0; }

extern "C" bool fn_0311a9c4(void* p) { return true; }

extern "C" void* fn_0311a9cc(const void*) { return 0; }

extern "C" bool fn_0311a9d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311a9e8(void*) {}

extern "C" void* fn_0311a9ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311ad34(void*, const void*) { return true; }
