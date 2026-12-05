#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02161de0(void*, const void*);

extern "C" unsigned char data_1002c298[];

extern "C" void* fn_02144378(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_02161de0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002c298;
    return storage;
}

extern "C" void fn_02161e44(void* object, unsigned flags);

extern "C" void fn_021443dc(void* object, unsigned flags) {
    teardown::destroy<fn_02161e44, 0, 0>(object, flags);
}

extern "C" bool fn_0214480c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 2) & 1; }

extern "C" bool fn_02144818(void*) { return false; }

extern "C" bool fn_02144820(void*) { return false; }

extern "C" bool fn_02144828(void* p) { return true; }

extern "C" bool fn_02144830(void* p) { return false; }

extern "C" bool fn_02144838(void* p) { return false; }

extern "C" bool fn_02144840(void*) { return true; }

extern "C" void fn_02144848(void*) {}

extern "C" void* fn_0214484c(void*, void*) { return 0; }

extern "C" int fn_02144854(const void*) { return 0; }

extern "C" bool fn_0214485c(void*, void*, void*) { return true; }

extern "C" void* fn_02144864(const void*) { return 0; }

extern "C" bool fn_0214486c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02144880(void*) {}

extern "C" void* fn_02144884(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214488c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02144894, Token, data_10487c98, data_10487c9c,
                            data_1002c224, Token, data_10487c90, data_10487c94, data_1002c214,
                            Pointer, data_1048739c, data_104873a0, data_1002c204, Token,
                            data_10487388, data_10487384, data_1002c1f4, Token, data_10487130,
                            data_10487158, data_1002c1e4, Pointer, data_10485ed4, data_10486d3c,
                            data_1002c1d4, Token, data_10485ed0, data_10486d38, data_1002c1c4);

extern "C" bool fn_02144894(const void*, const RuntimeTag* other) {
    return RuntimeType_02144894::isDerivedFrom(other);
}
