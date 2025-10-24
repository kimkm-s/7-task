#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <limits>
#include <iomanip>
using namespace std;

int main() {

    int n;
    cout << "숫자 개수를 입력하세요: ";
    while (!(cin >> n) || n <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "잘못된 입력입니다. 1 이상의 정수를 입력하세요: ";
    }

    vector<int> v(n);
    cout << "\n정수 " << n << "개를 입력하세요: ";
    for (int i = 0; i < n; i++) cin >> v[i];

    cout << "\n[입력된 벡터]\n";
    for (int x : v) cout << x << " ";
    cout << "\n\n";

    // std::sort (퀵/힙/삽입 혼합)
    vector<int> sorted = v;
    sort(sorted.begin(), sorted.end());
    cout << "[std::sort] 정렬된 결과: ";
    for (int x : sorted) cout << x << " ";
    cout << "\n";

    // std::stable_sort (상대적 순서 유지)
    vector<int> stable = v;
    stable_sort(stable.begin(), stable.end());
    cout << "[std::stable_sort] 결과: ";
    for (int x : stable) cout << x << " ";
    cout << "\n";

    // std::partial_sort (상위 3개만 정렬)
    vector<int> partial = v;
    int k = min(3, n);
    partial_sort(partial.begin(), partial.begin() + k, partial.end());
    cout << "[std::partial_sort] 상위 " << k << "개 정렬 결과: ";
    for (int x : partial) cout << x << " ";
    cout << "\n";

    // std::nth_element (중간 원소 위치)
    vector<int> nth = v;
    int mid = n / 2;
    nth_element(nth.begin(), nth.begin() + mid, nth.end());
    cout << "[std::nth_element] 중간값 근처 원소: " << nth[mid] << "\n";

    // std::is_sorted / std::is_sorted_until
    bool isSort = is_sorted(v.begin(), v.end());
    cout << "[std::is_sorted] 정렬됨?: " << boolalpha << isSort << "\n";
    auto until = is_sorted_until(v.begin(), v.end());
    if (until != v.end())
        cout << "[std::is_sorted_until] 정렬 깨지는 지점 값: " << *until << "\n";

    // std::inplace_merge (두 정렬 구간 합치기)
    vector<int> mergeTest = { 1, 3, 5, 2, 4, 6 };
    inplace_merge(mergeTest.begin(), mergeTest.begin() + 3, mergeTest.end());
    cout << "[std::inplace_merge] 결과: ";
    for (int x : mergeTest) cout << x << " ";
    cout << "\n";

    // std::make_heap
    vector<int> heap = v;
    make_heap(heap.begin(), heap.end());
    cout << "[std::make_heap] 힙 구조: ";
    for (int x : heap) cout << x << " ";
    cout << "\n";

    // std::push_heap
    heap.push_back(42);
    push_heap(heap.begin(), heap.end());
    cout << "[std::push_heap(42)] 결과: ";
    for (int x : heap) cout << x << " ";
    cout << "\n";

    //std::pop_heap
    pop_heap(heap.begin(), heap.end());
    cout << "[std::pop_heap] 결과(루트 뒤로 이동): ";
    for (int x : heap) cout << x << " ";
    cout << "\n";

    // std::sort_heap
    sort_heap(heap.begin(), heap.end());
    cout << "[std::sort_heap] 정렬 완료: ";
    for (int x : heap) cout << x << " ";
    cout << "\n";

    // std::lower_bound / std::upper_bound / std::equal_range / std::binary_search
    cout << "\n탐색할 값을 입력하세요: ";
    int target;
    cin >> target;

    bool found = binary_search(sorted.begin(), sorted.end(), target);
    cout << "[std::binary_search] " << (found ? "존재함" : "없음") << "\n";

    auto lower = lower_bound(sorted.begin(), sorted.end(), target);
    auto upper = upper_bound(sorted.begin(), sorted.end(), target);
    auto range = equal_range(sorted.begin(), sorted.end(), target);
    cout << "[std::lower_bound] 위치: " << (lower - sorted.begin()) << "\n";
    cout << "[std::upper_bound] 위치: " << (upper - sorted.begin()) << "\n";
    cout << "[std::equal_range] 구간: [" << (range.first - sorted.begin())
        << ", " << (range.second - sorted.begin()) << ")\n";

    // std::merge (두 정렬 구간 병합)
    vector<int> A = { 1, 3, 5, 7 };
    vector<int> B = { 2, 4, 6, 8 };
    vector<int> merged;
    merge(A.begin(), A.end(), B.begin(), B.end(), back_inserter(merged));
    cout << "[std::merge] 결과: ";
    for (int x : merged) cout << x << " ";
    cout << "\n";

    // std::set_union
    vector<int> set1 = { 1, 2, 3, 4, 5 };
    vector<int> set2 = { 4, 5, 6, 7, 8 };
    vector<int> result;

    set_union(set1.begin(), set1.end(), set2.begin(), set2.end(), back_inserter(result));
    cout << "[std::set_union] 합집합: ";
    for (int x : result) cout << x << " ";
    cout << "\n";
    result.clear();

    // std::set_intersection
    set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(), back_inserter(result));
    cout << "[std::set_intersection] 교집합: ";
    for (int x : result) cout << x << " ";
    cout << "\n";
    result.clear();

    // std::set_difference
    set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(), back_inserter(result));
    cout << "[std::set_difference] 차집합 (A - B): ";
    for (int x : result) cout << x << " ";
    cout << "\n";
    result.clear();

    // std::set_symmetric_difference
    set_symmetric_difference(set1.begin(), set1.end(), set2.begin(), set2.end(), back_inserter(result));
    cout << "[std::set_symmetric_difference] 대칭 차집합: ";
    for (int x : result) cout << x << " ";
    cout << "\n";

    // std::next_permutation / std::prev_permutation
    vector<int> perm = { 1, 2, 3 };
    cout << "\n[std::next_permutation / std::prev_permutation]\n";
    cout << "현재 순열: ";
    for (int x : perm) cout << x << " ";
    cout << "\n";

    next_permutation(perm.begin(), perm.end());
    cout << "다음 순열: ";
    for (int x : perm) cout << x << " ";
    cout << "\n";

    prev_permutation(perm.begin(), perm.end());
    cout << "이전 순열: ";
    for (int x : perm) cout << x << " ";
    cout << "\n";

    return 0;
}
