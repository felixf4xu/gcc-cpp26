## get gcc 16 with reflection

### get code
See https://gcc.gnu.org/bugzilla/show_bug.cgi?id=120775:

    git clone --branch reflection --depth 1 https://forge.sourceware.org/marek/gcc.git
### install requirememts
    sudo apt install -y build-essential git make gawk flex bison libgmp-dev libmpfr-dev libmpc-dev python3 binutils perl libisl-dev libzstd-dev tar gzip bzip2
### build with cmake
    export CC=/usr/bin/gcc-14
    export CXX=/usr/bin/g++-14
    ./configure  --disable-multilib --enable-languages=c,c++
    make -j 8
    sudo make install
### test version
    /usr/local/bin/g++ --version
    >g++ (GCC) 16.0.0 20250930 (experimental)

## Run this project
```sh
  cmake -B build -S . 
  cmake --build build
  ./build/gcc-cpp26
```  
(don't use vscode's integrated cmake UI/buttons to configure of build)

Make sure in cmake, `-freflection` is used.