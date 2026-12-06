#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016e244[];

extern "C" const float data_1016e1b0;

extern "C" void* fn_0295e294(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1016e244;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 44;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_1016e1b0;
            *(float*)(m2 + 4) = data_1016e1b0;
            *(float*)(m2 + 8) = data_1016e1b0;
        }
    }
    *(unsigned char*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0295e350(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0295e3a4(void* p) { return true; }

extern "C" bool fn_0295ee8c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0295eed0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0295f044(void* p) { return false; }

extern "C" bool fn_0295f04c(void* p) { return false; }

extern "C" bool fn_0295f054(void* p) { return true; }

extern "C" bool fn_0295f05c(void* p) { return false; }

extern "C" bool fn_0295f064(void* p) { return false; }

extern "C" bool fn_0295f06c(void* p) { return true; }

extern "C" int fn_0295f360(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0295f368(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0295f388(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0295f390(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e15c, data_1048e158, data_1016e1a0, Token,
                            data_10485ed8, data_10486e88, data_1016e190, Token, data_10485ed0,
                            data_10486d38, data_1016e180);

extern "C" bool fn_0295f39c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
