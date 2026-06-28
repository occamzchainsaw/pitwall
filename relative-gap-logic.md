# iRacing SDK — Relative Gap Calculation Logic

## Key Variables

| Variable | Type | Count | Description |
|---|---|---|---|
| `CarIdxLap` | int | 64 | Laps **started** by car index |
| `CarIdxLapCompleted` | int | 64 | Laps **completed** by car index |
| `CarIdxLapDistPct` | float | 64 | Lap progress as fraction 0.0–1.0 per car |
| `CarIdxEstTime` | float | 64 | **Elapsed** time into current lap (estimated via reference/ideal lap) |
| `CarIdxF2Time` | float | 64 | Race time behind leader (or fastest lap time otherwise) — pre-computed by iRacing |
| `CarIdxLastLapTime` | float | 64 | Cars last lap time |
| `CarIdxBestLapTime` | float | 64 | Cars best lap time |
| `CarIdxOnPitRoad` | bool | 64 | Car is on pit road |
| `CarIdxPosition` | int | 64 | Official race position |
| `CarDistAhead` | float | 1 | Distance to first car ahead of **player** in meters (not seconds) |
| `CarDistBehind` | float | 1 | Distance to first car behind **player** in meters (not seconds) |

---

## What CarIdxEstTime Actually Is

**Critical**: `CarIdxEstTime[i]` = time elapsed since car i last crossed the S/F line, as estimated using a reference/ideal lap profile for the track.

- Car further ahead on lap → **larger** EstTime
- Car near S/F line start → EstTime ≈ 0
- Car near S/F line end → EstTime ≈ avg_lap_time

This is NOT "time remaining to cross S/F line." The subtraction order in gap formulas reflects this.

---

## Quick Option: Use CarIdxF2Time

`CarIdxF2Time[i]` is already computed by iRacing and gives the gap between car `i` and the **race leader**. If you only need gap-from-leader, use this directly.

For relative gaps between arbitrary cars (e.g., car 5 to car 8), you need to compute it yourself using `CarIdxEstTime`.

---

## Step 1: Sort Cars by Race Position

Total track progress (descending = leader first):

```
total_dist[i] = CarIdxLap[i] + CarIdxLapDistPct[i]
```

Filter out invalid cars (`CarIdxLap[i] < 0` or `CarIdxLapDistPct[i] < 0`), sort descending by `total_dist`.

Result: `sorted_cars[]` where index 0 = race leader.

---

## Step 2: Gap Between Any Two Cars

Given car A is ahead of car B in sorted order:

```python
def gap(car_ahead, car_behind, avg_lap_time):
    lap_diff = CarIdxLap[car_ahead] - CarIdxLap[car_behind]
    return CarIdxEstTime[car_ahead] - CarIdxEstTime[car_behind] + lap_diff * avg_lap_time
    # Returns positive seconds: how far behind car_behind is
```

### Why this works

Both cars' EstTime values are measured on the same reference lap scale. When on the same lap:
- `EstTime[ahead]` is larger (more time elapsed into lap)
- Subtracting gives a positive time gap

When they straddle the S/F line (lap_diff = 1):

```
Car A: Lap 7, 10% done  → EstTime[A] ≈ 6s   (just crossed line)
Car B: Lap 6, 90% done  → EstTime[B] ≈ 54s  (about to cross line)
lap_diff = 1, avg_lap = 60s

gap = 6 - 54 + (1 × 60) = 12s ✓   (they're 20% of lap apart)
```

The `lap_diff × avg_lap_time` corrects for the lap counter reset at S/F. This is the only place where `avg_lap_time` matters, and it only kicks in when adjacent cars are on different lap counts.

### Getting avg_lap_time

Best options in order of preference:

```python
# Option 1: leader's last lap (most current, reflects track conditions)
avg_lap_time = CarIdxLastLapTime[sorted_cars[0]]

# Option 2: estimate from EstTime of any car not near S/F
avg_lap_time = CarIdxEstTime[car] / CarIdxLapDistPct[car]
# (avoid when LapDistPct < 0.05 — division becomes unreliable)

# Option 3: session best
avg_lap_time = CarIdxBestLapTime[sorted_cars[0]]
```

---

## Step 3: Gap from Leader (Cumulative)

For car at `sorted_cars[p]`:

```python
def gap_from_leader(p, avg_lap_time):
    leader = sorted_cars[0]
    target = sorted_cars[p]
    return gap(leader, target, avg_lap_time)
    # When lap_diff >= 1, consider showing "+1 Lap" instead of a large time value
```

This is equivalent to summing adjacent gaps down the order, but faster to compute directly.

---

## Step 4: Relative Gap (N Cars Ahead / Behind)

Find reference car's index in sorted order, then step by K:

```python
ref_idx = sorted_cars.index(my_car_idx)

def gap_to_car_ahead(k, avg_lap_time):
    target_idx = ref_idx - k            # lower index = further ahead
    if target_idx < 0:
        return None                     # fewer than k cars ahead
    car_ahead = sorted_cars[target_idx]
    return gap(car_ahead, my_car_idx, avg_lap_time)
    # positive value: you are this many seconds behind that car

def gap_to_car_behind(k, avg_lap_time):
    target_idx = ref_idx + k            # higher index = further behind
    if target_idx >= len(sorted_cars):
        return None
    car_behind = sorted_cars[target_idx]
    return gap(my_car_idx, car_behind, avg_lap_time)
    # positive value: that car is this many seconds behind you
```

For a relative timing screen showing ±3 cars around the player:

```python
for k in range(1, 4):
    ahead = gap_to_car_ahead(k, avg_lap_time)    # show as "-X.XXX"
    behind = gap_to_car_behind(k, avg_lap_time)  # show as "+X.XXX"
```

---

## Edge Cases

### S/F Line Wrap-Around
Handled automatically by `lap_diff × avg_lap_time`. No special case needed.

### Car on Pit Road
`CarIdxEstTime` may stall or jump while pitting (car decelerates, stops, accelerates). Options:
- Exclude pit-road cars from the relative display (`CarIdxOnPitRoad[i] == true`)
- Show their gap but mark them as "PIT"

### Lapped Cars in Relative View
When showing ±N around the player, a lapped car will appear with a large gap (e.g., 90 seconds when the lap is 60s). Decide a policy:
- **Skip lapped cars**: only include cars where `abs(CarIdxLap[car] - CarIdxLap[me]) <= 1`
- **Show "+1 Lap"**: when `lap_diff >= 1` in the gap formula, display the lap count instead

### Invalid / Inactive Cars
Skip cars where `CarIdxLap[i] < 0` or `CarIdxLapDistPct[i] < 0` or `CarIdxPosition[i] == 0`.

---

## Full Algorithm Summary

```
1.  total_dist[i]  = CarIdxLap[i] + CarIdxLapDistPct[i]
2.  sorted_cars    = valid cars sorted by total_dist descending
3.  ref_idx        = index of my car in sorted_cars
4.  avg_lap_time   = CarIdxLastLapTime[sorted_cars[0]]   (or estimate)

5.  for k in [1, 2, 3, ...]:
      car_ahead  = sorted_cars[ref_idx - k]
      car_behind = sorted_cars[ref_idx + k]

      gap_ahead  = EstTime[car_ahead]  - EstTime[me]        + (Lap[car_ahead]  - Lap[me])        * avg_lap_time
      gap_behind = EstTime[me]         - EstTime[car_behind] + (Lap[me]         - Lap[car_behind]) * avg_lap_time
```

`CarIdxEstTime` is the load-bearing piece. It converts track position (lap%) into a time value on a consistent scale so that simple subtraction gives meaningful time deltas — including across the S/F line boundary, as long as you add back the lap-count correction.
```
