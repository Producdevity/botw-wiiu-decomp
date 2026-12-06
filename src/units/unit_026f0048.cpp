#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026efecc(void* p) { return true; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026eff68(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026effbc(void* p) { return true; }

extern "C" void fn_026effc4(void* p) { *((unsigned char*)p + 32) = 0; }

extern "C" unsigned char data_10118d94[];

extern "C" int fn_0339a0d0(void*);

extern "C" void fn_0383e968(void*, int, int, int);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x1C];
    unsigned char registered;
    char unknown_21[3];
    int value_24;
};
} // namespace

extern "C" void fn_026effd0(void* object) {
    if (fn_0339a0d0(reinterpret_cast<Object*>(object)->owner) != 0) {
        if (reinterpret_cast<Object*>(object)->registered == 0) {
            fn_0383e968(reinterpret_cast<Object*>(object)->owner,
                        reinterpret_cast<int>(data_10118d94), 2,
                        reinterpret_cast<int>(&reinterpret_cast<Object*>(object)->value_24));
            reinterpret_cast<Object*>(object)->registered = 1;
        }
    } else {
        reinterpret_cast<Object*>(object)->registered = 0;
    }
}

extern "C" bool fn_026f0088(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026f0094(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026f00a0(void* p) { return false; }

extern "C" bool fn_026f00a8(void* p) { return false; }

extern "C" bool fn_026f00b0(void* p) { return true; }

extern "C" bool fn_026f00b8(void* p) { return false; }

extern "C" bool fn_026f00c0(void* p) { return false; }

extern "C" bool fn_026f00c8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026f00e0(const void* object) {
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

extern "C" void* fn_026f00e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026f0108(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026f0110(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c80c, data_1048c810, data_10118d84, Token,
                            data_10485ed8, data_10486e88, data_10118d74, Token, data_10485ed0,
                            data_10486d38, data_10118d64);

extern "C" bool fn_026f011c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
