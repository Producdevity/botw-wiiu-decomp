extern "C" void* fn_02b3fae8(void* p) { return (char*)p + 16; }

extern "C" void* fn_02b3faf0(void* p) { return (char*)p + 16; }

extern "C" void* fn_02b3faf8(void* p) { return (char*)p + 16; }

extern "C" bool fn_033a18b8(char* self);

extern "C" void fn_02b4006c(int value) { fn_033a18b8((char*)value); }

extern "C" int fn_02a2a398(void*, void*);

extern "C" void* data_1046378c;

extern "C" int fn_02b41c78(void* object, void* other) {
    if (data_1046378c != 0 && fn_02a2a398(other, object) != 0) {
        return 0;
    }
    return 1;
}
