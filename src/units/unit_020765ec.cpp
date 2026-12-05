#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000cdb8[];

extern "C" void* fn_0207645c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000cdb8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020764c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02076514(void*, void*) { return true; }

extern "C" void fn_020765e4(void*) {}

extern "C" unsigned data_1049b5d0;

extern "C" float data_1049b5d4;

extern "C" float data_1049b5d8;

extern "C" unsigned data_1049b5dc;

extern "C" const float data_1000cdb0;

extern "C" const float data_1000cdb4;

extern "C" void fn_020765ec() {
    data_1049b5d0 = 0;
    data_1049b5d4 = data_1000cdb0;
    data_1049b5d8 = data_1000cdb4;
    data_1049b5dc = 0x8004efu;
}

extern "C" bool fn_0207662c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02076638(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02076644(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02076650(void*) { return false; }

extern "C" bool fn_02076658(void*) { return false; }

extern "C" bool fn_02076660(void*) { return true; }

extern "C" bool fn_02076668(void*) { return false; }

extern "C" bool fn_02076670(void*) { return false; }

extern "C" bool fn_02076678(void*) { return true; }

extern "C" void fn_02076680(void*) {}

extern "C" void* fn_02076684(void*, void*) { return 0; }

extern "C" int fn_0207668c(const void*) { return 0; }

extern "C" bool fn_02076694(void*, void*, void*) { return true; }

extern "C" void* fn_0207669c(const void*) { return 0; }

extern "C" bool fn_020766a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020766b8(void*) {}

extern "C" void* fn_020766bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_020766c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486eb4, data_10486eb8, data_1000cd90, Token,
                            data_10485ed4, data_10486d3c, data_1000cd80, Token, data_10485ed0,
                            data_10486d38, data_1000cd70);

extern "C" bool fn_020766cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
