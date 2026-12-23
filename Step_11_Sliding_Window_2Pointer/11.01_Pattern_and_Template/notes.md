# 📖 Notes: Step 11.1 — Sliding Window Pattern & Template

> Core templates for Constant Window, Variable Longest/Smallest Window, and Subarray Counting (`atMost(K) - atMost(K - 1)`).
> Updated progressively as I work through problems.

---

## 🔑 Key Templates

### 1. Constant Window (Size `k`)
```cpp
int l = 0, r = k - 1;
// compute initial window [0..k-1]
while (r < n - 1) {
    // remove arr[l], l++, r++, add arr[r]
}
```

### 2. Variable Window (Expand & Shrink)
```cpp
int l = 0, r = 0, ans = 0;
while (r < n) {
    // include arr[r]
    while (/* window invalid */) {
        // remove arr[l]
        l++;
    }
    ans = max(ans, r - l + 1);
    r++;
}
```

---

## 📚 References

- 🌐 [takeUforward A2Z Sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/)
