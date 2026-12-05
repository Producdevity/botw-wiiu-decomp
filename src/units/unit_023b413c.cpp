#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" int data_1009e31c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023b3e9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1009e31c;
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

extern "C" void fn_023b3f30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023b3fc4(void* p) { return true; }

extern "C" bool fn_023b4350(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023b435c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023b4368(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023b4374(void* p) { return false; }

extern "C" bool fn_023b437c(void* p) { return false; }

extern "C" bool fn_023b438c(void* p) { return false; }

extern "C" bool fn_023b4394(void* p) { return false; }

extern "C" bool fn_023b439c(void* p) { return true; }

extern "C" void* fn_023b43a8(void*, void*) { return 0; }

extern "C" int fn_023b43b0(const void*) { return 0; }

extern "C" bool fn_023b43b8(void* p) { return true; }

extern "C" void* fn_023b43c0(const void*) { return 0; }

extern "C" bool fn_023b43c8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023b43dc(void*) {}

extern "C" void* fn_023b43e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b459c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a604, data_1048a608, data_1009e2ec, Token,
                            data_10485ed4, data_10486d3c, data_1009e2dc, Token, data_10485ed0,
                            data_10486d38, data_1009e2cc);

extern "C" bool fn_023b45a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
