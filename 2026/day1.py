counts = {}
with open("input.txt", "r") as f:
    for line in f.readlines():
        num = int(line)
        if num in counts:
            counts[num] += 1
        else:
            counts[num] = 0

sorted_counts = sorted(counts.items(), key=lambda x: x[1], reverse=True)
print(sorted_counts)

part_one = 1
part_two = 1
for i in range(3):
    part_one *= sorted_counts[i][0]
    part_two *= sorted_counts[-(i+1)][0]

print(f"Part One: {part_one}")
print(f"Part Two: {part_two}")
