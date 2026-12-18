# C++ 26 Template

Starter project for C++26 development with a dev container and persistent build cache.

Dependencies are managed with CPM.cmake. The application uses raylib for graphics
and EnTT for entity-component-system functionality; the test suite uses GoogleTest
(GTest).


# Build the docker
```sh
docker build -t cpp_template .
```

# Run things
```
Usage: ./run.sh [OPTIONS] [COMMAND]

Commands:
  test              Configure, build, and run the GTest suite (default)
  app               Build and run the main application executable
  docs              Build HTML documentation with Doxygen to ./build_docs/...
  build             Build targets only without execution
  bash              Open an interactive shell inside the container

Options:
  -j <N>            Number of parallel build jobs (default: 2 or $BUILD_JOBS)
  -c, --clean       Wipe /build directory inside the container before running

Static Analysis & Sanitizers:
  --tidy            Run clang-tidy during compilation
  --cppcheck        Run cppcheck during compilation
  --analyzer        Enable GCC static analyzer (-fanalyzer)
  --all-static      Enable clang-tidy, cppcheck, and -fanalyzer together
  --asan            Enable AddressSanitizer & UndefinedBehaviorSanitizer
  --tsan            Enable ThreadSanitizer (data-race detection)

General:
  -h, --help        Show this help message and exit

Examples:
  ./run.sh -c test                    # Clean build and run tests
  ./run.sh --tidy -j 4 build          # Build with clang-tidy on 4 cores
  ./run.sh --asan test                # Run tests instrumented with ASan/UBSan
  ./run.sh --all-static -c build      # Clean build running all static analyzers
```

# Just test
```sh
./run.sh test -j 8
```

# Just run
```sh
./run.sh app -j 8
```

### Clean build cache, run all static analysers, and run tests (on 8 cores)
```sh
./run.sh -c --all-static test -j 8
```

### Make some Doxygen docs in ./build_docs/...
```sh
./run.sh docs
```
