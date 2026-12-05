#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02344874(void*, const void*);

extern "C" unsigned char data_100a5744[];

extern "C" void* fn_023e010c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02344874(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a5744;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e0170(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023e01cc(void*, void*) { return true; }

extern "C" bool fn_023e0548(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023e0554(void*) { return false; }

extern "C" bool fn_023e055c(void*) { return false; }

extern "C" bool fn_023e0564(void* p) { return true; }

extern "C" bool fn_023e056c(void* p) { return false; }

extern "C" bool fn_023e0574(void* p) { return false; }

extern "C" bool fn_023e057c(void*) { return true; }

extern "C" void fn_023e0584(void*) {}

extern "C" void* fn_023e0588(void*, void*) { return 0; }

extern "C" int fn_023e0590(const void*) { return 0; }

extern "C" bool fn_023e0598(void*, void*, void*) { return true; }

extern "C" void* fn_023e05a0(const void*) { return 0; }

extern "C" bool fn_023e05a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e05bc(void*) {}

extern "C" void* fn_023e05c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e05c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_023e0620, Token, data_1048a7f0, data_1048a7f4,
                            data_100a56b0, Token, data_104877bc, data_104877c0, data_100a56a0,
                            Pointer, data_1048739c, data_104873a0, data_100a5690, Token,
                            data_10487388, data_10487384, data_100a5680, Token, data_10487130,
                            data_10487158, data_100a5670, Pointer, data_10485ed4, data_10486d3c,
                            data_100a5660, Token, data_10485ed0, data_10486d38, data_100a5650);

extern "C" bool fn_023e0620(const void*, const RuntimeTag* other) {
    return RuntimeType_023e0620::isDerivedFrom(other);
}
