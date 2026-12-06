#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" int fn_0383f578(void*, int);

extern "C" int data_1015ad08;

namespace {
struct OwnerSubobjectContext {
    void* owner;
    char unknown_4[0x7C];
    char member[1];
};
} // namespace

extern "C" void fn_028e17d8(void** object) {
    if (fn_0383f578(reinterpret_cast<OwnerSubobjectContext*>(object)->member, 1) == 0) {
        fn_0383e968(
            reinterpret_cast<OwnerSubobjectContext*>(object)->owner,
            reinterpret_cast<int>(&data_1015ad08), 1,
            reinterpret_cast<int>(reinterpret_cast<OwnerSubobjectContext*>(object)->member));
    }
}

extern "C" float data_1015acc0;

extern "C" void fn_028e1a5c(void* object) { *(float*)((char*)object + 72) = data_1015acc0; }

extern "C" bool fn_028e2890(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e289c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e28a8(void* p) { return false; }

extern "C" bool fn_028e28b0(void* p) { return false; }

extern "C" bool fn_028e28b8(void* p) { return true; }

extern "C" bool fn_028e28c0(void* p) { return false; }

extern "C" bool fn_028e28c8(void* p) { return true; }

extern "C" int fn_028e28e0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028e28e8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028e2908(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e2910(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048db8c, data_1048db88, data_1015ac90, Token,
                            data_10485ed8, data_10486e88, data_1015ac80, Token, data_10485ed0,
                            data_10486d38, data_1015ac70);

extern "C" bool fn_028e291c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
