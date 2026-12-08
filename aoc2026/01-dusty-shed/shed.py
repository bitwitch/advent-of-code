import sys

if len(sys.argv) < 2:
    print("Must supply filepath to puzzle input")
    sys.exit(1)
file_path = sys.argv[1]
ids = {}
with open(file_path, "r") as file:
    for line in file:
        id = int(line)
        if id not in ids:
            ids[id] = 0
        ids[id] += 1
sorted_ids = sorted(ids, key=ids.get, reverse=True)
print(f"part one: {sorted_ids[0] * sorted_ids[1] * sorted_ids[2]}")
print(f"part two: {sorted_ids[-1] * sorted_ids[-2] * sorted_ids[-3]}")
