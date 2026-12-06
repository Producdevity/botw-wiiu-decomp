#include "botw/runtime_type_chain.h"

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" int fn_0383f578(void*, int);

extern "C" int data_1015ad08;

namespace {
struct Object {
    void* owner;
    char unknown_4[0x7C];
    char member[1];
};
} // namespace

extern "C" void fn_028e17d8(void** object) {
    if (fn_0383f578(((Object*)object)->member, 1) == 0) {
        fn_0383e968(((Object*)object)->owner, (int)&data_1015ad08, 1,
                    (int)((Object*)object)->member);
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

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028e28e0(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028e28e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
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
