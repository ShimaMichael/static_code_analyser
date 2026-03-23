import matplotlib.pyplot as plt

# X axis (LOC)
loc = [10, 20, 40]

# -------- WITHOUT CACHE --------
no_cache = {
    "1 thread": [471, 1033, 2226],
    "4 threads": [149, 362, 700],
    "8 threads": [197, 284, 474],
    "16 threads": [103, 290, 394],
}

plt.figure()
for label, values in no_cache.items():
    plt.plot(loc, values, marker='o', label=label)

plt.title("Performance vs LOC (No Cache)")
plt.xlabel("Lines of Code (K)")
plt.ylabel("Time (ms)")
plt.legend()
plt.grid()

plt.savefig("no_cache_performance.png")
plt.show()


# -------- WITH CACHE --------
cache = {
    "1 thread": [462, 1133, 1934],
    "4 threads": [142, 353, 722],
    "8 threads": [100, 261, 425],
    "16 threads": [90, 232, 388],
}

plt.figure()
for label, values in cache.items():
    plt.plot(loc, values, marker='o', label=label)

plt.title("Performance vs LOC (Cache Enabled)")
plt.xlabel("Lines of Code (K)")
plt.ylabel("Time (ms)")
plt.legend()
plt.grid()

plt.savefig("cache_performance.png")
plt.show()