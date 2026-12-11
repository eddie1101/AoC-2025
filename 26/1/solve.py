hist = {}
with open("input", "r") as f:
    for l in f:
        if int(l) not in hist:
            hist[int(l)] = 1
        else:
            hist[int(l)] += 1

ids = sorted(hist.items(), key=lambda item: item[1])
print(ids[-1][0] * ids[-2][0] * ids[-3][0])
print(ids[0][0] * ids[1][0] * ids[2][0])
