import numpy as np
import matplotlib.pyplot as plt
from collections import Counter
import sys

raw_times = []

print("Press Ctrl+C to show graph.")

try:
	for line in sys.stdin:
		parts = line.split()
		if not parts:
			continue
			
		timestamp = parts[0]
		
		time_per_second = timestamp.split('.')[0]
		
		raw_times.append(time_per_second)

except KeyboardInterrupt:

	counts = Counter(raw_times)
	
	sorted_times = sorted(counts.keys())

	frequencies = [counts[t] for t in sorted_times]

	np_freq = np.array(frequencies)

	plt.figure(figsize=(10, 5))
	plt.plot(sorted_times, frequencies, marker='o', linestyle='-')
	
	plt.xticks(rotation=45)
	plt.xlabel('Seconds')
	plt.ylabel('Events/sec')
	plt.title('Frequency and TCP packets number')
	plt.grid(True)
	plt.tight_layout()
	
	print("Showing plot...")
	plt.show()
