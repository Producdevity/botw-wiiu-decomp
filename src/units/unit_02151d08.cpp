#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02151bb8(void*) {}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02151bbc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002f1e0[];

extern "C" void* fn_02151c10(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002f1e0;
    return storage;
}

extern "C" void fn_02151c74(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02151cfc(void*, void*) { return true; }

extern "C" unsigned data_104a25d0;

extern "C" float data_104a25d4;

extern "C" float data_104a25d8;

extern "C" unsigned data_104a25dc;

extern "C" const float data_1002f1d8;

extern "C" const float data_1002f1dc;

extern "C" void fn_02151d08() {
    data_104a25d0 = 0;
    data_104a25d4 = data_1002f1d8;
    data_104a25d8 = data_1002f1dc;
    data_104a25dc = 0x8004efu;
}

extern "C" bool fn_02151d48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02151d54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02151d60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02151d6c(void*) { return false; }

extern "C" bool fn_02151d74(void*) { return false; }

extern "C" void fn_02151d80(void*) {}

extern "C" bool fn_02151d84(void* p) { return false; }

extern "C" bool fn_02151d8c(void* p) { return false; }

extern "C" bool fn_02151d94(void*) { return true; }

extern "C" void fn_02151d9c(void*) {}

extern "C" void* fn_02151da0(void*, void*) { return 0; }

extern "C" int fn_02151da8(const void*) { return 0; }

extern "C" bool fn_02151db0(void*, void*, void*) { return true; }

extern "C" void* fn_02151db8(const void*) { return 0; }

extern "C" bool fn_02151dc0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02151dd4(void*) {}

extern "C" void* fn_02151dd8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02151de4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487dd0, data_10487dd4, data_1002f1c8, Token,
                            data_10485ed4, data_10486d3c, data_1002f1b8, Token, data_10485ed0,
                            data_10486d38, data_1002f1a8);

extern "C" bool fn_02151dec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
