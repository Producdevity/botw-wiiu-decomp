#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026c9df8(void*, const void*);

extern "C" unsigned char data_1013f4a0[];

extern "C" void* fn_02824070(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_026c9df8(storage, arg);
    *(const void**)((char*)storage + 12) = data_1013f4a0;
    return storage;
}

extern "C" void fn_026c9e94(void* object, unsigned flags);

extern "C" void fn_028240d4(void* object, unsigned flags) {
    teardown::destroy<fn_026c9e94, 0, 0>(object, flags);
}

extern "C" bool fn_028244cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028244d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028244e4(void*) { return false; }

extern "C" bool fn_028244ec(void*) { return false; }

extern "C" bool fn_028244f4(void* p) { return true; }

extern "C" bool fn_028244fc(void* p) { return false; }

extern "C" bool fn_02824504(void* p) { return false; }

extern "C" bool fn_0282450c(void*) { return true; }

extern "C" void fn_02824514(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02824524(const void* object) {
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

extern "C" void* fn_0282452c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0282454c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02824554(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02824560(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d390, data_1048d394, data_1013f44c, Pointer,
                            data_1048c690, data_1048c68c, data_1013f43c, Pointer, data_10485ed8,
                            data_10486e88, data_1013f42c, Pointer, data_10485ed0, data_10486d38,
                            data_1013f41c);

extern "C" bool fn_02824568(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
