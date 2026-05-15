# Help

## How to run

### Ex 3.1

```bash
docker run --rm -v $PWD:/home/klee/work \
    -ti --ulimit='stack=-1:-1' klee/klee

cd work/

# 1. Create dedicated folders for binaries and test outputs
mkdir -p build
mkdir -p klee_results

# 2. Compile treetable.c into the build directory
clang -I /home/klee/klee_src/include -emit-llvm -c -g -O0 \
      -Xclang -disable-O0-optnone TreeTable/treetable.c -o build/treetable.bc

# 3. Loop through your symbolic test files dynamically
for test_file in Ex3SymbTestSuite/*.c; do

    # Extract just the filename without the path and .c extension (e.g., "test_add")
    f=$(basename "$test_file" .c)

    echo "========================================"
    echo "Processing $f..."
    echo "========================================"

    # Compile the test file and put the binary in build/
    clang -I /home/klee/klee_src/include -I TreeTable -emit-llvm -c -g -O0 \
          -Xclang -disable-O0-optnone "Ex3SymbTestSuite/${f}.c" -o "build/${f}.bc"

    # Link the test bitcode with the treetable bitcode in build/
    llvm-link "build/${f}.bc" build/treetable.bc -o "build/${f}_linked.bc"

    # Clean up previous KLEE outputs for this test if they exist
    # (KLEE will throw an error if the output directory already exists)
    rm -rf "klee_results/${f}"

    # Run KLEE and force it to save outputs into our organized folder
    klee --emit-all-errors --output-dir="klee_results/${f}" "build/${f}_linked.bc"

done
```

### Ex 3.2

docker

```bash
python3 decode_treetable_ktest.py klee_results/test_add > Ex3ConcTestSuite/atest_add.c
python3 decode_treetable_ktest.py klee_results/test_get_first_key > Ex3ConcTestSuite/test_get_first_key.c
python3 decode_treetable_ktest.py klee_results/test_get_greater_than > Ex3ConcTestSuite/test_get_greater_than.c
python3 decode_treetable_ktest.py klee_results/test_get > Ex3ConcTestSuite/test_get.c
```

### Ex 3.3

run this locally

```bash
mkdir -p build/coverage_bin

# 1. Compile and run each test to generate individual .profraw files
for test_file in Ex3ConcTestSuite/*.c; do
    filename=$(basename "$test_file" .c)
    echo "=== Compiling and running $filename ==="

    # Compile with -DNDEBUG so failing asserts don't prevent coverage generation
    clang -fprofile-instr-generate -fcoverage-mapping -DNDEBUG -I TreeTable \
          "$test_file" TreeTable/treetable.c -o "build/coverage_bin/$filename"

    # Run and generate .profraw
    LLVM_PROFILE_FILE="build/coverage_bin/${filename}.profraw" "./build/coverage_bin/$filename"
done

# 2. Merge ALL raw profile data into a single file
echo "=== Merging profiles ==="
llvm-profdata merge -sparse build/coverage_bin/*.profraw -o build/coverage_bin/merged.profdata

# 3. Build the object list for llvm-cov using a Bash array (safer than strings)
FIRST_OBJ=""
OBJECT_ARGS=()

for test_file in Ex3ConcTestSuite/*.c; do
    filename=$(basename "$test_file" .c)
    if [ -z "$FIRST_OBJ" ]; then
        FIRST_OBJ="build/coverage_bin/$filename"
    else
        # ADD TO ARRAY LIKE THIS:
        OBJECT_ARGS+=("-object=build/coverage_bin/$filename")
    fi
done

# 4. Generate the combined coverage report
echo "=== Generating combined coverage report ==="
# Use "${OBJECT_ARGS[@]}" to safely expand the array
llvm-cov show "$FIRST_OBJ" "${OBJECT_ARGS[@]}" \
         -instr-profile="build/coverage_bin/merged.profdata" \
         -show-line-counts-or-regions TreeTable/treetable.c > Ex3CodeCoverage.txt
```

---

Forget this
This is to create the coverages individually for each test

```bash
mkdir -p build/coverage_bin
mkdir -p coverage

for test_file in Ex3ConcTestSuite/*_concrete.c; do
    # Extract the base name of the file (e.g., Ex3_test_add_concrete)
    filename=$(basename "$test_file" .c)

    echo "=== Running coverage for $filename ==="

    # 2. Compile the test with the TreeTable source code
    # Output the executable to the dedicated build folder
    clang -fprofile-instr-generate -fcoverage-mapping -I TreeTable \
          "$test_file" TreeTable/treetable.c -o "build/coverage_bin/$filename"

    # 3. Run the executable to generate the raw profile data
    # Save the .profraw file alongside the executable
    LLVM_PROFILE_FILE="build/coverage_bin/${filename}.profraw" "./build/coverage_bin/$filename"

    # 4. Merge the raw profile data into a format llvm-cov can use
    # Output the .profdata to the build folder as well
    llvm-profdata merge -sparse "build/coverage_bin/${filename}.profraw" -o "build/coverage_bin/${filename}.profdata"

    # 5. Generate the coverage report and save it to the report folder
    # Because we ran `mkdir -p` earlier, this directory is guaranteed to exist
    llvm-cov show "./build/coverage_bin/$filename" -instr-profile="build/coverage_bin/${filename}.profdata" \
             -show-line-counts-or-regions > "coverage/${filename}_coverage.txt"

    echo "Report generated: coverage/${filename}_coverage.txt"
    echo ""
done
```
