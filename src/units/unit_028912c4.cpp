#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02890b2c(void*, const void*);

extern "C" unsigned char data_1014f904[];

extern "C" void* fn_028911a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02890b2c(storage, a);
    *(const void**)((char*)storage + 12) = data_1014f904;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_02890bb8(void* object, unsigned flags);

extern "C" void fn_02891214(void* object, unsigned flags) {
    teardown::destroy<fn_02890bb8, 0, 0>(object, flags);
}

extern "C" unsigned data_104ec250;

extern "C" float data_104ec254;

extern "C" float data_104ec258;

extern "C" unsigned data_104ec25c;

extern "C" const float data_1014f8fc;

extern "C" const float data_1014f900;

extern "C" void fn_028912c4() {
    data_104ec250 = 0;
    data_104ec254 = data_1014f8fc;
    data_104ec258 = data_1014f900;
    data_104ec25c = 0x8004efu;
}

extern "C" bool fn_02891304(void*) { return false; }

extern "C" bool fn_0289130c(void*) { return false; }

extern "C" bool fn_02891314(void* p) { return true; }

extern "C" bool fn_0289131c(void* p) { return false; }

extern "C" bool fn_02891324(void* p) { return false; }

extern "C" bool fn_0289132c(void*) { return true; }

extern "C" void fn_02891334(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02891344(const void* object) {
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

extern "C" void* fn_0289134c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0289136c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02891374(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d930, data_1048d934, data_1014f8ec, Pointer,
                            data_1048c0f4, data_1048c0f8, data_1014f8dc, Pointer, data_10485ed8,
                            data_10486e88, data_1014f8cc, Pointer, data_10485ed0, data_10486d38,
                            data_1014f8bc);

extern "C" bool fn_028914f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
