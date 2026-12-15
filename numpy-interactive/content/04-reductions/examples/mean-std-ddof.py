import numpy as np

daily = np.array([12, 8, 12])

average = np.mean(daily)
spread = np.std(daily, ddof=0)
print(round(float(average), 2))
print(round(float(spread), 2))
