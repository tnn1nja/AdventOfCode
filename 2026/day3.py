board = []
with open("input.txt", "r") as f:
    board = [list(x.strip()) for x in f.readlines()]

def is_tree(x, y):
    return 0 <= x < len(board) and\
        0 <= y < len(board[x]) and\
        board[x][y] == '#'

def is_straight_tree_square(x, y, length):
    return is_tree(x+length, y) and\
        is_tree(x, y+length) and\
        is_tree(x+length, y+length)

def is_skewed_tree_square(x, y, length, skew):
    return is_tree(x+skew, y+length) and\
        is_tree(x+skew+length, y+length-skew) and\
        is_tree(x+length, y-skew)
    
total_straight_squares = 0
total_skewed_squares = 0
for x in range(len(board)):
    for y in range(len(board[x])):
        if is_tree(x, y):
            for length in range(1, len(board[x])-y):
                total_straight_squares += is_straight_tree_square(x, y, length)
                for skew in range(1, len(board)-x-length):
                    total_skewed_squares += is_skewed_tree_square(x, y, length, skew)

print(f"Part One: {total_straight_squares}")
print(f"Part Two: {total_straight_squares+total_skewed_squares}")