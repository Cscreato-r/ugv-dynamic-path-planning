Approach:
The algorithm uses A* search for path planning and replans whenever a new obstacle
appears on the current path. This simulates a dynamic environment where obstacles
are not known beforehand.

Key Idea:
1. Plan an initial path using A*.
2. Move step by step along the path.
3. If a new obstacle appears, re-run A* from the current position.
4. Continue until the goal is reached.

Measures of Effectiveness:
- Path length
- Nodes expanded
- Number of replans
- Computation time

Files:
dynamic_ugv.c
README.md
UGV_Dynamic_Obstacles_Assignment.docx

Compile:
gcc dynamic_ugv.c

Run:
./a.out
