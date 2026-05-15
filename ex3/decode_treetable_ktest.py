import subprocess, pathlib, sys

if len(sys.argv) < 2:
    print("Usage: python3 decode_treetable_ktest.py <klee-out-dir>")
    sys.exit(1)

ktest_dir = pathlib.Path(sys.argv[1])
tests = []

for f in sorted(ktest_dir.glob("*.ktest")):
    # Run ktest-tool to extract data
    result = subprocess.run(["ktest-tool", str(f)], capture_output=True, text=True)
    ints = {}
    current_name = None

    # Check for corresponding KLEE error files (e.g., .assert.err, .ptr.err)
    err_files = list(ktest_dir.glob(f"{f.stem}.*.err"))
    is_err = len(err_files) > 0
    err_tags = [e.name.split(".")[-2] for e in err_files] if is_err else []

    for line in result.stdout.splitlines():
        if "name:" in line:
            current_name = line.split("'")[1]
        if current_name and "int :" in line:
            ints[current_name] = int(line.split(":")[-1].strip())
            current_name = None

    tests.append((f.name, ints, is_err, err_tags))

# Print the C test suite boilerplate
print('#include "treetable.h"')
print("#include <assert.h>")
print("#include <stdio.h>\n")

for fname, ints, is_err, err_tags in tests:
    if is_err:
        tag_str = f" // TRIGGERED ERROR: {' '.join(err_tags).upper()} FAIL"
    else:
        tag_str = ""
    print(f"/* From {fname}: {ints}{tag_str} */")

print("\nint main(void) {")
print('    printf("Concrete test suite from KLEE output for TreeTable.\\n");')
print("    /* Paste test logic here using the values above. */")
print("    return 0;")
print("}")
