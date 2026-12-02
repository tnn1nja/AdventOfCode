waypoints = ["r", "o", "y", "g", "b", "v"]

def calculate_distance(program):
    pos = 0
    total_distance = 0
    for goal in program:
        distance = (waypoints.index(goal)-pos)%len(waypoints)
        total_distance += distance if distance != 0 else len(waypoints)
        pos = waypoints.index(goal)
    return total_distance

def optimise_program(program):
    return sorted(program, key=lambda x: (waypoints.index(x)*-1)%len(waypoints))

with open("input.txt", "r") as f:
    unoptimised_program = list(f.readline())

part_one = calculate_distance(unoptimised_program)
print(f"Part One: {part_one}")

part_two = calculate_distance(optimise_program(unoptimised_program))
print(f"Part Two: {part_two}")