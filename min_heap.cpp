#include <iostream>
#include <vector>
using namespace std;

class MinHeap {
    vector<int> a;
    void up(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (a[p] <= a[i]) break;
            swap(a[p], a[i]); i = p;
        }
    }
    void down(int i) {
        int n = (int)a.size();
        while (true) {
            int smallest = i, l = 2*i + 1, r = 2*i + 2;
            if (l < n && a[l] < a[smallest]) smallest = l;
            if (r < n && a[r] < a[smallest]) smallest = r;
            if (smallest == i) break;
            swap(a[i], a[smallest]); i = smallest;
        }
    }
public:
    void insert(int x) { a.push_back(x); up((int)a.size() - 1); }
    void removeMin() {
        if (a.empty()) { cout << "Heap empty\n"; return; }
        a[0] = a.back(); a.pop_back();
        if (!a.empty()) down(0);
    }
    int getMin() const { return a.at(0); }
    void display() const { for (int x : a) cout << x << ' '; cout << '\n'; }
};
int main() {
    MinHeap h; for (int x : {20, 5, 15, 22, 9}) h.insert(x);
    h.display(); cout << "Minimum: " << h.getMin() << '\n';
    h.removeMin(); h.display();
}
