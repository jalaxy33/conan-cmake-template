#include <iostream>
#include <zlib.h>

int main(int, char**){
    std::cout << "Hello, from try-conan!\n";
    std::cout << "ZLIB version: " << ZLIB_VERSION << std::endl;
    return 0;
}
