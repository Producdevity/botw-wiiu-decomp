#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02546094(void* object, unsigned flags);

extern "C" void fn_026e4004(void* object, unsigned flags) {
    teardown::destroy<fn_02546094, 0, 0>(object, flags);
}

extern "C" void fn_026e4a68(void* p, unsigned* q) {
    if (q) {
        const unsigned* s = *(const unsigned**)((char*)p + 56);
        q[0] = s[0];
        q[1] = s[1];
        q[2] = s[2];
    }
}

extern "C" bool fn_026e4c60(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026e4ca4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e4cb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e4cbc(void* p) { return false; }

extern "C" bool fn_026e4cc4(void* p) { return false; }

extern "C" bool fn_026e4ccc(void* p) { return true; }

extern "C" bool fn_026e4cd4(void* p) { return false; }

extern "C" bool fn_026e4cdc(void* p) { return false; }

extern "C" bool fn_026e4ce4(void* p) { return true; }

extern "C" int fn_026e4e8c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026e4e94(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026e4eb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e4ebc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" float fn_026e4ec8(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c794, data_1048c798, data_10116b5c, Pointer,
                            data_1048b854, data_1048b850, data_10116b4c, Pointer, data_10485ed8,
                            data_10486e88, data_10116b3c, Pointer, data_10485ed0, data_10486d38,
                            data_10116b2c);

extern "C" bool fn_026e4ed4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
