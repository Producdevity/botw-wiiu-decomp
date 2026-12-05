#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1010d874[];

extern "C" void* fn_026a6a20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010d874;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026a6a84(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026a6ad8(void*, void*) { return true; }

extern "C" void fn_026a6b0c(void*) {}

extern "C" unsigned data_104ddb64;

extern "C" float data_104ddb68;

extern "C" float data_104ddb6c;

extern "C" unsigned data_104ddb70;

extern "C" const float data_1010d86c;

extern "C" const float data_1010d870;

extern "C" void fn_026a6b14() {
    data_104ddb64 = 0;
    data_104ddb68 = data_1010d86c;
    data_104ddb6c = data_1010d870;
    data_104ddb70 = 0x8004efu;
}

extern "C" bool fn_026a6b54(void*) { return false; }

extern "C" bool fn_026a6b5c(void*) { return false; }

extern "C" bool fn_026a6b64(void* p) { return true; }

extern "C" bool fn_026a6b6c(void* p) { return false; }

extern "C" bool fn_026a6b74(void* p) { return false; }

extern "C" bool fn_026a6b7c(void*) { return true; }

extern "C" void fn_026a6b84(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026a6b94(const void* object) {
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

extern "C" void* fn_026a6b9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a6bbc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a6bc4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c554, data_1048c558, data_1010d83c, Token,
                            data_10485ed8, data_10486e88, data_1010d82c, Token, data_10485ed0,
                            data_10486d38, data_1010d81c);

extern "C" bool fn_026a6bd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
