#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1006235c[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022529f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1006235c;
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

extern "C" void fn_02252a90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02252ae4(void* p) { return true; }

extern "C" bool fn_02252f48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02252f54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02252f60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02252f6c(void* p) { return false; }

extern "C" bool fn_02252f74(void* p) { return false; }

extern "C" bool fn_02252f7c(void* p) { return true; }

extern "C" bool fn_02252f84(void* p) { return false; }

extern "C" bool fn_02252f8c(void* p) { return false; }

extern "C" bool fn_02252f94(void* p) { return true; }

extern "C" void* fn_02252fa0(void*, void*) { return 0; }

extern "C" int fn_02252fa8(const void*) { return 0; }

extern "C" bool fn_02252fb0(void* p) { return true; }

extern "C" void* fn_02252fb8(const void*) { return 0; }

extern "C" bool fn_02252fc0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02252fd4(void*) {}

extern "C" void* fn_02252fd8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02253190(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489058, data_1048905c, data_1006231c, Token,
                            data_10485ed4, data_10486d3c, data_1006230c, Token, data_10485ed0,
                            data_10486d38, data_100622fc);

extern "C" bool fn_02253198(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
