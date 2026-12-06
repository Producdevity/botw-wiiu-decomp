#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025d0b50(void* object, unsigned flags);

extern "C" void fn_025cffdc(void* object, unsigned flags) {
    teardown::destroy<fn_025d0b50, 0, 0>(object, flags);
}

extern "C" unsigned data_104d46d4;

extern "C" float data_104d46d8;

extern "C" float data_104d46dc;

extern "C" unsigned data_104d46e0;

extern "C" const float data_100eeaa0;

extern "C" const float data_100eeaa4;

extern "C" void fn_025d02a4() {
    data_104d46d4 = 0;
    data_104d46d8 = data_100eeaa0;
    data_104d46dc = data_100eeaa4;
    data_104d46e0 = 0x8004efu;
}

extern "C" bool fn_025d02e4(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025d02f0(void* p) { return false; }

extern "C" bool fn_025d02f8(void* p) { return false; }

extern "C" bool fn_025d0300(void* p) { return true; }

extern "C" bool fn_025d0308(void* p) { return false; }

extern "C" bool fn_025d0310(void* p) { return false; }

extern "C" bool fn_025d0318(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025d0330(const void* object) {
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

extern "C" void* fn_025d0338(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025d0358(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d0360(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048bdb4, data_1048bdb8, data_100eea80, Pointer,
                            data_1048bdac, data_1048bdb0, data_100eea70, Pointer, data_1048bda4,
                            data_1048bda8, data_100eea60, Token, data_10485ed8, data_10486e88,
                            data_100eea50, Token, data_10485ed0, data_10486d38, data_100eea40);

extern "C" bool fn_025d0414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
