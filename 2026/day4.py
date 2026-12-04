wildcard = "?"

def matches(x, y):
    return x == wildcard or y == wildcard or x == y

def valid_pattern(barcode, pattern):
    for i in range(len(barcode)):
        pattern_index = i%len(pattern)
        if matches(barcode[i], pattern[pattern_index]):
            if pattern[pattern_index] == wildcard:
                pattern[pattern_index] = barcode[i]
        else:
            return False
    return True

def get_min_instructions(barcode):
    barcode = list(barcode)
    for i in range(1, len(barcode)):
        if matches(barcode[i], barcode[0]):
            pattern = barcode[:i]
            if valid_pattern(barcode[i:], pattern):
                return len(pattern)
    return len(barcode)

part_one = 0
part_two = 0
with open("input.txt", "r") as f:
    part_two_barcode = ""
    for line in f:
        line = line.rstrip()
        part_two_barcode += line
        part_one += get_min_instructions(line)
    part_two = get_min_instructions(part_two_barcode)

print(f"Part One: {part_one}")
print(f"Part Two: {part_two}")