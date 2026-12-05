#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_102d1978[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03501084(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102d1978;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03501120(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03501174(void* p) { return true; }

extern "C" unsigned data_10555908;

extern "C" float data_1055590c;

extern "C" float data_10555910;

extern "C" unsigned data_10555914;

extern "C" const float data_102d1970;

extern "C" const float data_102d1974;

extern "C" void fn_035014cc() {
    data_10555908 = 0;
    data_1055590c = data_102d1970;
    data_10555910 = data_102d1974;
    data_10555914 = 0x8004efu;
}

extern "C" bool fn_0350150c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03501518(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03501524(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03501530(void* p) { return false; }

extern "C" bool fn_03501538(void* p) { return false; }

extern "C" bool fn_03501540(void* p) { return true; }

extern "C" bool fn_03501548(void* p) { return false; }

extern "C" bool fn_03501550(void* p) { return false; }

extern "C" bool fn_03501558(void* p) { return true; }

extern "C" void* fn_03501564(void*, void*) { return 0; }

extern "C" int fn_0350156c(const void*) { return 0; }

extern "C" bool fn_03501574(void* p) { return true; }

extern "C" void* fn_0350157c(const void*) { return 0; }

extern "C" bool fn_03501584(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03501598(void*) {}

extern "C" void* fn_0350159c(const void*, unsigned int) { return 0; }

extern "C" bool fn_03501754(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd58, data_1049400c, data_102d1948, Token,
                            data_10485ed4, data_10486d3c, data_102d1938, Token, data_10485ed0,
                            data_10486d38, data_102d1928);

extern "C" bool fn_0350175c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
