#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" int data_1002adb0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0213cba4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1002adb0;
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

extern "C" void fn_0213cc38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0213d12c(void* p) { return true; }

extern "C" bool fn_0213d4cc(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0213d4d8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0213d4e4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0213d4f0(void* p) { return false; }

extern "C" bool fn_0213d4f8(void* p) { return false; }

extern "C" bool fn_0213d508(void* p) { return false; }

extern "C" bool fn_0213d510(void* p) { return false; }

extern "C" bool fn_0213d518(void* p) { return true; }

extern "C" void* fn_0213d524(void*, void*) { return 0; }

extern "C" int fn_0213d52c(const void*) { return 0; }

extern "C" bool fn_0213d534(void* p) { return true; }

extern "C" void* fn_0213d53c(const void*) { return 0; }

extern "C" bool fn_0213d544(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0213d558(void*) {}

extern "C" void* fn_0213d55c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0213d718(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c0c, data_10487c10, data_1002ad20, Token,
                            data_10485ed4, data_10486d3c, data_1002ad10, Token, data_10485ed0,
                            data_10486d38, data_1002ad00);

extern "C" bool fn_0213d720(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
