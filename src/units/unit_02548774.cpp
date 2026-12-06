#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_025479c8(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02547afc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02547b50(void* p) { return true; }

extern "C" void fn_025484d0(void* object, float x, float y, float z) {
    *(float*)((char*)object + 100) = x * z;
    *(float*)((char*)object + 104) = y * z;
}

struct Vec3 {
    int x, y, z;
};
extern "C" void fn_025484e4(char* self, Vec3* out) { *out = *(Vec3*)(self + 88); }

extern "C" unsigned data_104d0258;

extern "C" float data_104d025c;

extern "C" float data_104d0260;

extern "C" unsigned data_104d0264;

extern "C" const float data_100db8c4;

extern "C" const float data_100db8c8;

extern "C" void fn_02548774() {
    data_104d0258 = 0;
    data_104d025c = data_100db8c4;
    data_104d0260 = data_100db8c8;
    data_104d0264 = 0x8004efu;
}

extern "C" bool fn_025487b4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02548928(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02548934(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02548940(void* p) { return false; }

extern "C" bool fn_02548948(void* p) { return false; }

extern "C" bool fn_02548950(void* p) { return true; }

extern "C" bool fn_02548958(void* p) { return false; }

extern "C" bool fn_02548960(void* p) { return false; }

extern "C" bool fn_02548968(void* p) { return true; }

extern "C" int fn_02548acc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02548ad4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02548af4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02548afc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b85c, data_1048b858, data_100db784, Token,
                            data_10485ed8, data_10486e88, data_100db774, Token, data_10485ed0,
                            data_10486d38, data_100db764);

extern "C" bool fn_02548b08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
