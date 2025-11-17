"""
Disk Scheduling Visualization
-----------------------------
This script generates a bar chart comparing the total head movement
obtained from the C++ simulation program for the FCFS, SCAN and C-SCAN
disk-scheduling algorithms.

Before running this script, replace the values inside 'head_movement'
with the results that your C++ program printed.
"""

import matplotlib.pyplot as plt

# ------------------------------------------------------------
algorithms = ["FCFS", "SCAN", "C-SCAN"]

# Replace this list with the values printed by your C++ code
head_movement = [13011, 7424, 9917]

# ------------------------------------------------------------
# 2) Create bar chart
# ------------------------------------------------------------
plt.figure(figsize=(8, 5))
plt.bar(algorithms, head_movement)

plt.title("Comparación del movimiento total del cabezal")
plt.xlabel("Algoritmo de planificación de disco")
plt.ylabel("Movimiento total del cabezal (cilindros)")

plt.tight_layout()

# Save the figure as PNG so you can include it in LaTeX
plt.savefig("head_movement_comparison.png", dpi=300)
plt.close()

print("Gráfica generada correctamente: head_movement_comparison.png")
