waypoints = ["r", "o", "y", "g", "b", "v"]

part_one = 0
with open("input.txt", "r") as f:
    pos = 0
    for goal in f.readline():
        distance = (waypoints.index(goal)-pos)%len(waypoints)
        part_one += distance if distance != 0 else len(waypoints)
        pos = waypoints.index(goal)

print(f"Part One: {part_one}")