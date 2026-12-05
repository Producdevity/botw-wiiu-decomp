#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1009c96c[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023aa4a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009c96c;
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

extern "C" void fn_023aa544(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023aa66c(void* p) { return true; }

extern "C" unsigned data_104bfd50;

extern "C" float data_104bfd54;

extern "C" float data_104bfd58;

extern "C" unsigned data_104bfd5c;

extern "C" const float data_1009c964;

extern "C" const float data_1009c968;

extern "C" void fn_023aa804() {
    data_104bfd50 = 0;
    data_104bfd54 = data_1009c964;
    data_104bfd58 = data_1009c968;
    data_104bfd5c = 0x8004efu;
}

extern "C" bool fn_023aa844(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023aa850(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023aa85c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023aa868(void* p) { return false; }

extern "C" bool fn_023aa870(void* p) { return false; }

extern "C" bool fn_023aa880(void* p) { return false; }

extern "C" bool fn_023aa888(void* p) { return false; }

extern "C" bool fn_023aa890(void* p) { return true; }

extern "C" void* fn_023aa89c(void*, void*) { return 0; }

extern "C" int fn_023aa8a4(const void*) { return 0; }

extern "C" bool fn_023aa8ac(void* p) { return true; }

extern "C" void* fn_023aa8b4(const void*) { return 0; }

extern "C" bool fn_023aa8bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023aa8d0(void*) {}

extern "C" void* fn_023aa8d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023aaa90(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a574, data_1048a578, data_1009c938, Token,
                            data_10485ed4, data_10486d3c, data_1009c928, Token, data_10485ed0,
                            data_10486d38, data_1009c918);

extern "C" bool fn_023aaa98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
