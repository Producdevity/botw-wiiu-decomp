#include "botw/byaml_iter.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_0311e734(void* storage) { return zeroed_pair::construct(storage); }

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
