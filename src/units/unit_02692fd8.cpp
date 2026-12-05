#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1010b1d0[];

extern "C" void* fn_02692d24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010b1d0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02692d88(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_02692fd0(void*) {}

extern "C" unsigned data_104dcc98;

extern "C" float data_104dcc9c;

extern "C" float data_104dcca0;

extern "C" unsigned data_104dcca4;

extern "C" const float data_1010b1c8;

extern "C" const float data_1010b1cc;

extern "C" void fn_02692fd8() {
    data_104dcc98 = 0;
    data_104dcc9c = data_1010b1c8;
    data_104dcca0 = data_1010b1cc;
    data_104dcca4 = 0x8004efu;
}

extern "C" bool fn_02693018(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02693024(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02693030(void*) { return false; }

extern "C" bool fn_02693038(void*) { return false; }

extern "C" bool fn_02693040(void* p) { return true; }

extern "C" bool fn_02693048(void*, void*) { return true; }

extern "C" bool fn_02693050(void* p) { return false; }

extern "C" bool fn_02693058(void* p) { return false; }

extern "C" bool fn_02693060(void*) { return true; }

extern "C" void fn_02693068(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02693078(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02693080(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026930a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026930a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c4d8, data_1048c4dc, data_1010b190, Token,
                            data_10485ed8, data_10486e88, data_1010b180, Token, data_10485ed0,
                            data_10486d38, data_1010b170);

extern "C" bool fn_026930b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
