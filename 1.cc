#include <bits/stdc++.h>
using namespace std;

struct Stats {
  long long comparisons = 0;
  int maxDepth = 0;
};

int partitionRandom(vector<int> &a, int l, int r, Stats &s) {
  int pivotIndex = l + rand() % (r - l + 1);
  swap(a[pivotIndex], a[r]);
  int pivot = a[r];

  int i = l - 1;
  for (int j = l; j < r; j++) {
    s.comparisons++;
    if (a[j] <= pivot) {
      i++;
      swap(a[i], a[j]);
    }
  }
  swap(a[i + 1], a[r]);
  return i + 1;
}

int medianOfThree(vector<int> &a, int l, int r, Stats &s) {
  int m = l + (r - l) / 2;

  s.comparisons++;
  if (a[l] > a[m])
    swap(a[l], a[m]);

  s.comparisons++;
  if (a[l] > a[r])
    swap(a[l], a[r]);

  s.comparisons++;
  if (a[m] > a[r])
    swap(a[m], a[r]);

  return m;
}

int partitionMedian(vector<int> &a, int l, int r, Stats &s) {
  int pivotIndex = medianOfThree(a, l, r, s);
  swap(a[pivotIndex], a[r]);
  int pivot = a[r];

  int i = l - 1;
  for (int j = l; j < r; j++) {
    s.comparisons++;
    if (a[j] <= pivot) {
      i++;
      swap(a[i], a[j]);
    }
  }
  swap(a[i + 1], a[r]);
  return i + 1;
}

void quicksortRandom(vector<int> &a, int l, int r, Stats &s, int depth) {
  if (l < r) {
    s.maxDepth = max(s.maxDepth, depth);
    int p = partitionRandom(a, l, r, s);
    quicksortRandom(a, l, p - 1, s, depth + 1);
    quicksortRandom(a, p + 1, r, s, depth + 1);
  }
}

void quicksortMedian(vector<int> &a, int l, int r, Stats &s, int depth) {
  if (l < r) {
    s.maxDepth = max(s.maxDepth, depth);
    int p = partitionMedian(a, l, r, s);
    quicksortMedian(a, l, p - 1, s, depth + 1);
    quicksortMedian(a, p + 1, r, s, depth + 1);
  }
}

double avgLongLong(const vector<long long> &v) {
  return accumulate(v.begin(), v.end(), 0.0) / v.size();
}

double avgInt(const vector<int> &v) {
  return accumulate(v.begin(), v.end(), 0.0) / v.size();
}

template <typename T> T minv(const vector<T> &v) {
  return *min_element(v.begin(), v.end());
}

template <typename T> T maxv(const vector<T> &v) {
  return *max_element(v.begin(), v.end());
}

double percentImprovement(double oldValue, double newValue) {
  return ((oldValue - newValue) / oldValue) * 100.0;
}

int main() {
  srand(time(0));

  const int n = 1000;
  const int trials = 100;

  vector<long long> compRand, compMed;
  vector<int> depthRand, depthMed;

  double totalTimeRand = 0.0;
  double totalTimeMed = 0.0;

  for (int t = 0; t < trials; t++) {
    vector<int> base(n);
    for (int i = 0; i < n; i++)
      base[i] = rand();

    vector<int> a = base;
    Stats s1;

    auto start1 = chrono::high_resolution_clock::now();
    quicksortRandom(a, 0, n - 1, s1, 1);
    auto end1 = chrono::high_resolution_clock::now();

    double time1 = chrono::duration<double, milli>(end1 - start1).count();
    totalTimeRand += time1;

    compRand.push_back(s1.comparisons);
    depthRand.push_back(s1.maxDepth);

    vector<int> b = base;
    Stats s2;

    auto start2 = chrono::high_resolution_clock::now();
    quicksortMedian(b, 0, n - 1, s2, 1);
    auto end2 = chrono::high_resolution_clock::now();

    double time2 = chrono::duration<double, milli>(end2 - start2).count();
    totalTimeMed += time2;

    compMed.push_back(s2.comparisons);
    depthMed.push_back(s2.maxDepth);
  }

  double avgCompRand = avgLongLong(compRand);
  double avgCompMed = avgLongLong(compMed);

  long long minCompRand = minv(compRand);
  long long maxCompRand = maxv(compRand);
  long long minCompMed = minv(compMed);
  long long maxCompMed = maxv(compMed);

  long long rangeCompRand = maxCompRand - minCompRand;
  long long rangeCompMed = maxCompMed - minCompMed;

  double avgDepthRand = avgInt(depthRand);
  double avgDepthMed = avgInt(depthMed);

  double avgTimeRand = totalTimeRand / trials;
  double avgTimeMed = totalTimeMed / trials;

  double compImprovement = percentImprovement(avgCompRand, avgCompMed);
  double depthImprovement = percentImprovement(avgDepthRand, avgDepthMed);
  double timeImprovement = percentImprovement(avgTimeRand, avgTimeMed);

  cout << fixed << setprecision(2);

  cout << "Standard Randomized QuickSort:\n";
  cout << "Average Comparisons: " << avgCompRand << "\n";
  cout << "Minimum Comparisons: " << minCompRand << "\n";
  cout << "Maximum Comparisons: " << maxCompRand << "\n";
  cout << "Difference (Max - Min): " << rangeCompRand << "\n";
  cout << "Average Depth: " << avgDepthRand << "\n";
  cout << "Observed Runtime (ms): " << avgTimeRand << "\n\n";

  cout << "Median-of-Three QuickSort:\n";
  cout << "Average Comparisons: " << avgCompMed << "\n";
  cout << "Minimum Comparisons: " << minCompMed << "\n";
  cout << "Maximum Comparisons: " << maxCompMed << "\n";
  cout << "Difference (Max - Min): " << rangeCompMed << "\n";
  cout << "Average Depth: " << avgDepthMed << "\n";
  cout << "Observed Runtime (ms): " << avgTimeMed << "\n\n";

  cout << "Comparison Efficiency:\n";
  cout << "Percent Improvement in Average Comparisons: " << compImprovement
       << "%\n\n";

  cout << "Depth Improvement:\n";
  cout << "Percent Improvement in Average Depth: " << depthImprovement
       << "%\n\n";

  cout << "Runtime Improvement:\n";
  cout << "Percent Improvement in Average Runtime: " << timeImprovement
       << "%\n\n";

  cout << "Variance Analysis:\n";
  cout << "Standard Randomized Comparison Range: " << rangeCompRand << "\n";
  cout << "Median-of-Three Comparison Range: " << rangeCompMed << "\n";

  if (rangeCompRand > rangeCompMed) {
    cout << "Standard Randomized QuickSort showed a wider gap between minimum "
            "and maximum comparisons.\n";
  } else if (rangeCompMed > rangeCompRand) {
    cout << "Median-of-Three QuickSort showed a wider gap between minimum and "
            "maximum comparisons.\n";
  } else {
    cout << "Both methods showed the same comparison range.\n";
  }

  return 0;
}
