import matplotlib.pyplot as plt

loc_labels = ["10K", "20K", "40K"]
x = [0, 1, 2]

# -------- RAW DATA --------
no_cache = {
    "1 thread": [471, 1033, 2226],
    "4 threads": [149, 362, 700],
    "8 threads": [197, 284, 474],
    "16 threads": [103, 290, 394],
}

cache = {
    "1 thread": [462, 1133, 1934],
    "4 threads": [142, 353, 722],
    "8 threads": [100, 261, 425],
    "16 threads": [90, 232, 388],
}

# -------- SPEEDUP FUNCTION --------
def compute_speedup(data):
    base = data["1 thread"]
    speedup = {}

    for key, values in data.items():
        speedup[key] = [
            base[i] / values[i] for i in range(len(values))
        ]

    return speedup

# -------- NO CACHE SPEEDUP --------
no_cache_speedup = compute_speedup(no_cache)

plt.figure()
for label, values in no_cache_speedup.items():
    plt.plot(x, values, marker='o', label=label)

plt.title("Speedup vs Threads (No Cache)")
plt.xlabel("Lines of Code")
plt.ylabel("Speedup (relative to 1 thread)")
plt.xticks(x, loc_labels)
plt.legend()
plt.grid()

plt.savefig("no_cache_speedup.png")
plt.show()


# -------- CACHE SPEEDUP --------
cache_speedup = compute_speedup(cache)

plt.figure()
for label, values in cache_speedup.items():
    plt.plot(x, values, marker='o', label=label)

plt.title("Speedup vs Threads (Cache Enabled)")
plt.xlabel("Lines of Code")
plt.ylabel("Speedup (relative to 1 thread)")
plt.xticks(x, loc_labels)
plt.legend()
plt.grid()

plt.savefig("cache_speedup.png")
plt.show()