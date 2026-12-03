waypoints = ['R', 'O', 'Y', 'G', 'B', 'V']
pos_map = {letter: idx for idx, letter in enumerate(waypoints)}
REPEAT_PENALTY = len(waypoints)  # 6 units

instruction_stream = ['O', 'B', 'B', 'V', 'B'] #will be a txt file with waypoints listed as they should be followed


current_pos = pos_map['R']
total_distance = 0

for target in instruction_stream:
  target_pos = pos_map[target]

  if target_pos == current_pos:
    total_distance += REPEAT_PENALTY
  else:
    total_distance += (target_pos - current_pos) % len(waypoints)

  current_pos = target_pos

print(f'Total distance covered: {total_distance}')  # Output: 16