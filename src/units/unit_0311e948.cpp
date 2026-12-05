#include "botw/byaml_iter.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0311e734(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" bool fn_030e5570(const ByamlIter* iter, int* value, const char* key);

extern "C" void fn_0311e864(int* value, const ByamlIter* iter, const char* key) {
    fn_030e5570(iter, value, key);
}

extern "C" unsigned data_1054b220;

extern "C" float data_1054b224;

extern "C" float data_1054b228;

extern "C" unsigned data_1054b22c;

extern "C" const float data_102836b0;

extern "C" const float data_102836b4;

extern "C" void fn_0311e948() {
    data_1054b220 = 0;
    data_1054b224 = data_102836b0;
    data_1054b228 = data_102836b4;
    data_1054b22c = 0x8004efu;
}
