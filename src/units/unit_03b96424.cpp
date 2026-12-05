extern "C" void fn_03b96358(void* object) {
    *(int*)object = 0;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" int fn_03b96368(void* p) { return -1; }

extern "C" bool fn_03b96370(void* p) { return false; }

extern "C" bool fn_03b96378(void* p) { return false; }
