extern "C" {
extern unsigned char data_10463e84;
}

extern "C" unsigned char fn_02c34d30(void) { return data_10463e84; }

extern "C" {
extern unsigned char data_10463e85;
}

extern "C" unsigned char fn_02c34d3c(void) { return data_10463e85; }

extern "C" {
extern unsigned char data_10463e86;
}

extern "C" unsigned char fn_02c34d48(void) { return data_10463e86; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c34d54(void* storage) {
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

extern "C" int fn_034e3200(void*);

extern "C" void* data_1046ff38;

extern "C" unsigned char fn_02c3557c(void) {
    int result = 0;
    if (fn_034e3200(data_1046ff38) != 0) {
        result = 1;
    }
    return result;
}
