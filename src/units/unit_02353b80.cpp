#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1008cdc4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0234fe1c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02353894(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0234fe1c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008cdc4;
    void* member = (char*)storage + 72;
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

extern "C" void fn_0234ff10(void* object, unsigned flags);

extern "C" void fn_02353928(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0234ff10, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104bad6c;

extern "C" float data_104bad70;

extern "C" float data_104bad74;

extern "C" unsigned data_104bad78;

extern "C" const float data_1008cdbc;

extern "C" const float data_1008cdc0;

extern "C" void fn_02353b80() {
    data_104bad6c = 0;
    data_104bad70 = data_1008cdbc;
    data_104bad74 = data_1008cdc0;
    data_104bad78 = 0x8004efu;
}

extern "C" bool fn_02353bc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02353bcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02353bd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02353be4(void* p) { return false; }

extern "C" bool fn_02353bec(void* p) { return false; }

extern "C" bool fn_02353bf4(void* p) { return true; }

extern "C" bool fn_02353bfc(void* p) { return false; }

extern "C" bool fn_02353c04(void* p) { return false; }

extern "C" bool fn_02353c0c(void* p) { return true; }

extern "C" void* fn_02353c18(void*, void*) { return 0; }

extern "C" int fn_02353c20(const void*) { return 0; }

extern "C" bool fn_02353c28(void* p) { return true; }

extern "C" void* fn_02353c30(const void*) { return 0; }

extern "C" bool fn_02353c38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02353c4c(void*) {}

extern "C" void* fn_02353c50(const void*, unsigned int) { return 0; }

extern "C" bool fn_02353e08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a034, data_1048a038, data_1008cd9c, Pointer,
                            data_1048a01c, data_1048a020, data_1008cd8c, Pointer, data_10485ed4,
                            data_10486d3c, data_1008cd7c, Pointer, data_10485ed0, data_10486d38,
                            data_1008cd6c);

extern "C" bool fn_02353e10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
