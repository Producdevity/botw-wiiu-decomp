#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100fa7b8[];

extern "C" void* fn_02628cb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fa7b8;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02628d14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02628d68(void*, void*) { return true; }

extern "C" int fn_0339aaa8(void* owner);

extern "C" void fn_02628d70(void** object);

extern "C" void fn_02628d80(void** object);

extern "C" void fn_02628d90(void** object) {
    if (fn_0339aaa8(*object) != 0) {
        fn_02628d70(object);
        return;
    }
    fn_02628d80(object);
}

extern "C" void fn_02628dec(void*) {}

extern "C" unsigned data_104d7740;

extern "C" float data_104d7744;

extern "C" float data_104d7748;

extern "C" unsigned data_104d774c;

extern "C" const float data_100fa7b0;

extern "C" const float data_100fa7b4;

extern "C" void fn_02628df4() {
    data_104d7740 = 0;
    data_104d7744 = data_100fa7b0;
    data_104d7748 = data_100fa7b4;
    data_104d774c = 0x8004efu;
}

extern "C" bool fn_02628e34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02628e40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02628e4c(void*) { return false; }

extern "C" bool fn_02628e54(void*) { return false; }

extern "C" bool fn_02628e5c(void* p) { return true; }

extern "C" bool fn_02628e64(void* p) { return false; }

extern "C" bool fn_02628e6c(void* p) { return false; }

extern "C" bool fn_02628e74(void*) { return true; }

extern "C" void fn_02628e7c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02628e8c(const void* object) {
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

extern "C" void* fn_02628e94(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02628eb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02628ebc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c06c, data_1048c070, data_100fa790, Token,
                            data_10485ed8, data_10486e88, data_100fa780, Token, data_10485ed0,
                            data_10486d38, data_100fa770);

extern "C" bool fn_02628ec8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
