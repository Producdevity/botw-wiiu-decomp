#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02bc116c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101b7c50[];

extern "C" void* fn_02bc11c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101b7c50;
    return storage;
}

extern "C" unsigned data_1050e760;

extern "C" float data_1050e764;

extern "C" float data_1050e768;

extern "C" unsigned data_1050e76c;

extern "C" const float data_101b7c48;

extern "C" const float data_101b7c4c;

extern "C" void fn_02bc12b4() {
    data_1050e760 = 0;
    data_1050e764 = data_101b7c48;
    data_1050e768 = data_101b7c4c;
    data_1050e76c = 0x8004efu;
}

extern "C" bool fn_02bc12f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc1300(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc130c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc1318(void*) { return false; }

extern "C" bool fn_02bc1320(void*) { return false; }

extern "C" bool fn_02bc1328(void*, void*) { return true; }

extern "C" void fn_02bc1334(void*) {}

extern "C" bool fn_02bc133c(void* p) { return false; }

extern "C" bool fn_02bc1344(void* p) { return false; }

extern "C" bool fn_02bc134c(void*) { return true; }

extern "C" void fn_02bc1354(void*) {}

extern "C" void* fn_02bc1358(void*, void*) { return 0; }

extern "C" int fn_02bc1360(const void*) { return 0; }

extern "C" bool fn_02bc1368(void*, void*, void*) { return true; }

extern "C" void* fn_02bc1370(const void*) { return 0; }

extern "C" bool fn_02bc1378(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc138c(void*) {}

extern "C" void* fn_02bc1390(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc139c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc50, data_104905b4, data_101b7c18, Token,
                            data_10485ed4, data_10486d3c, data_101b7c08, Token, data_10485ed0,
                            data_10486d38, data_101b7bf8);

extern "C" bool fn_02bc13a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
