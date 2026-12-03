class Forest:
    def __init__(self, filename):
        with open(filename, "r") as f:
            self.board = [list(x.strip()) for x in f.readlines()]
        self.size = len(self.board)

    def is_tree(self, x, y):
        return self._is_valid_coords(x, y) and \
            self.board[x][y] == '#'

    def _is_valid_coords(self, x, y):
        return 0 <= x < len(self.board) and\
            0 <= y <= len(self.board[x])

    def get_tree_square_counts(self):
        total_straight_squares = 0
        total_skewed_squares = 0
        for x in range(self.size-1):
            for y in range(self.size-1):
                if self.is_tree(x, y):
                    for length in range(1, self.size-y):
                        if self._is_straight_tree_square_root(x, y, length):
                            total_straight_squares += 1
                        for skew in range(1, self.size-x-length):
                            if self._is_skewed_tree_square_root(x, y, length, skew):
                                total_skewed_squares += 1
        return (total_straight_squares, total_skewed_squares)

    def _is_straight_tree_square_root(self, x, y, length):
        return self.is_tree(x+length, y) and\
            self.is_tree(x, y+length) and\
            self.is_tree(x+length, y+length)

    def _is_skewed_tree_square_root(self, x, y, length, skew):
        return self.is_tree(x+skew, y+length) and\
            self.is_tree(x+length+skew, y+length-skew) and\
            self.is_tree(x+length, y-skew)


forest = Forest("input.txt")
straight_squares, skewed_squares = forest.get_tree_square_counts()
print(f"Part One: {straight_squares}")
print(f"Part Two: {straight_squares + skewed_squares}")