from itertools import product

# my first approach for part one. genuinely ass looking code, but i'll leave it for others to laugh at :)
#for i in range(rows-1):
#   for j in range(columns-1):
#       if map_rows[i][j] == '#':
#           for k in range(j+1, columns):
#               if map_rows[i][k] == '#' and (i+k-j) < rows and map_rows[i+k-j][j] == '#' and map_rows[i+k-j][k] == '#':
#                   squares += 1

# much better looking second iteration of the code above, now supporting rotated squares!(tm)
def find_squares(forest_map: list[str], rotated=False) -> int:
    if not forest_map: return 0

    columns = len(forest_map[0])
    rows    = len(forest_map)
    squares = 0

    for x1, y1 in product(range(rows-1), range(columns-1)):
        if forest_map[x1][y1] != '#': continue
        for x2, y2 in product(range(x1, rows) if rotated else [x1], range(y1+1, columns)):
            if forest_map[x2][y2] != '#': continue
            x_offset=x2-x1
            y_offset=y2-y1
            x3, y3 = x1+y_offset, y1-x_offset
            x4, y4 = x2+y_offset, y2-x_offset
            if (rows > x3 >= 0 and columns > y3 >= 0 and
                rows > x4 >= 0 and columns > y4 >= 0 and
                forest_map[x3][y3] == '#' and forest_map[x4][y4] == '#'):
                    squares += 1

    return squares


input_map = []
input_file_path = "./input.txt"
with open(input_file_path, "r", encoding="utf-8") as input_file:
    for line in input_file:
        line_s = line.strip()
        if not line_s:
            continue
        input_map.append(line_s)

rotated = True # False for part one, True for part two

print(find_squares(input_map, rotated))
