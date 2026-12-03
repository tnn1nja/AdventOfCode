board = []
with open("test.txt", "r") as f:
    board = [list(x.strip()) for x in f.readlines()]

def is_tree(x, y):
    return x < len(board) and\
        y < len(board[x]) and\
        board[x][y] == '#'

def is_tree_square(x, y, length):
    return is_tree(x+length, y) and\
        is_tree(x, y+length) and\
        is_tree(x+length, y+length)

total_squares = 0
for x in range(len(board)):
    for y in range(len(board[x])):
        if is_tree(x, y):
            for length in range(1, len(board[x])-y):
                total_squares += is_tree_square(x, y, length)

print(total_squares)