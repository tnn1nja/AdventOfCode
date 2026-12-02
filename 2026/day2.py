waypoints = ["r", "o", "y", "g", "b", "v"]

part_one_distance = 0
with open("input.txt", "r") as f:
    pos = 0
    for goal in f.readline():
        pos = (pos+waypoints.index(goal))%len(waypoints)
        part_one_distance += (waypoints.index(goal)-pos)%len(waypoints)

print(f"Part One Distance: {part_one_distance}")