"""Compare the executable with a list model, including boundary operations."""
import random
import subprocess
import sys


def check(executable, operations):
    values = []
    expected = []
    for operation in operations:
        op, *args = operation
        if op == 0:
            expected.append(str(len(values)))
        elif op == 1:
            values.insert(args[0], args[1])
        elif op == 2:
            index = args[0]
            expected.append(str(values[index] if 0 <= index < len(values) else -1))
        elif op == 3:
            values.pop(args[0])
        else:
            expected.append(" ".join(map(str, values)) if values else "-1")
    data = str(len(operations)) + "\n"
    data += "\n".join(" ".join(map(str, op)) for op in operations) + "\n"
    result = subprocess.run([executable], input=data, text=True,
                            capture_output=True, check=True)
    assert result.stdout.splitlines() == expected, (data, result.stdout, expected)


executable = sys.argv[1] if len(sys.argv) > 1 else "./build/code"
check(executable, [])
check(executable, [(0,), (1, 0, 1), (1, 0, 2), (1, 2, 3), (4,),
                   (2, 1), (1, 2, 4), (4,), (3, 2), (4,), (1, 0, 5),
                   (2, 3), (2, 4), (3, 0), (4,), (0,)])
check(executable, [(4,), (2, 0), (1, 0, 2147483647), (4,), (3, 0),
                   (0,), (4,), (1, 0, 1), (2, -1), (2, 1), (3, 0), (4,)])
for seed in range(200):
    rng = random.Random(seed)
    operations = []
    length = 0
    for _ in range(1000):
        op = rng.randrange(5)
        if op == 3 and length == 0:
            op = 1
        if op == 1:
            operations.append((op, rng.randrange(length + 1),
                               rng.randint(1, 2147483647)))
            length += 1
        elif op == 2:
            operations.append((op, rng.randint(-1, length + 1)))
        elif op == 3:
            operations.append((op, rng.randrange(length)))
            length -= 1
        else:
            operations.append((op,))
    check(executable, operations)
print("Passed sample, boundary cases, and 200 randomized cases.")
