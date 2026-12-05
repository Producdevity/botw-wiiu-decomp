#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1029c65c[];

extern "C" const unsigned char data_1029c66c[];

extern "C" const unsigned char data_1029c684[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_0327105c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1029c65c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1029c66c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1029c684;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_032710d4(void* p) { return true; }

extern "C" bool fn_032710dc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10492944, data_10492948, data_1029c1a0, Token,
                            data_10485cd8, data_10485cdc, data_1029c190, Token, data_10485cd0,
                            data_10485cd4, data_1029c180);

extern "C" bool fn_03271110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_032711dc(void* p) { return false; }

extern "C" const float data_1029c1b8;

extern "C" float fn_03271220(void* p) { return data_1029c1b8; }

extern "C" bool fn_0327122c(void* p) { return false; }

extern "C" bool fn_03271234(void* p) { return false; }

extern "C" bool fn_03271244(void* p) { return false; }

extern "C" bool fn_0327124c(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1029c72c[];

extern "C" void* fn_032713d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1029c72c;
    return storage;
}

extern "C" bool fn_0327143c(void*, void*) { return true; }

extern "C" void fn_03271638(void*) {}

extern "C" unsigned data_1054ca10;

extern "C" float data_1054ca14;

extern "C" float data_1054ca18;

extern "C" unsigned data_1054ca1c;

extern "C" const float data_1029c724;

extern "C" const float data_1029c728;

extern "C" void fn_03271640() {
    data_1054ca10 = 0;
    data_1054ca14 = data_1029c724;
    data_1054ca18 = data_1029c728;
    data_1054ca1c = 0x8004efu;
}

extern "C" bool fn_03271680(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0327168c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03271698(void*) { return false; }

extern "C" bool fn_032716a0(void*) { return false; }

extern "C" bool fn_032716a8(void* p) { return true; }

extern "C" bool fn_032716b0(void* p) { return false; }

extern "C" bool fn_032716b8(void* p) { return false; }

extern "C" bool fn_032716c0(void*) { return true; }

extern "C" void fn_032716c8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_032716d8(const void* object) {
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

extern "C" void* fn_032716e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03271700(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_03271708(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
