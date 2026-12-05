#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" int data_1001b0d4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_020da370(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1001b0d4;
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

extern "C" void fn_020da404(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020da480(void* p) { return true; }

extern "C" bool fn_020da80c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_020da818(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_020da824(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_020da830(void* p) { return false; }

extern "C" bool fn_020da838(void* p) { return false; }

extern "C" bool fn_020da848(void* p) { return false; }

extern "C" bool fn_020da850(void* p) { return false; }

extern "C" bool fn_020da858(void* p) { return true; }

extern "C" void* fn_020da864(void*, void*) { return 0; }

extern "C" int fn_020da86c(const void*) { return 0; }

extern "C" bool fn_020da874(void* p) { return true; }

extern "C" void* fn_020da87c(const void*) { return 0; }

extern "C" bool fn_020da884(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_020da898(void*) {}

extern "C" void* fn_020da89c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020daa58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875f4, data_104875f8, data_1001b094, Token,
                            data_10485ed4, data_10486d3c, data_1001b084, Token, data_10485ed0,
                            data_10486d38, data_1001b074);

extern "C" bool fn_020daa60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
