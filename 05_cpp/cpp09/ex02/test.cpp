#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cassert>
#include <iomanip>
#include <string>

struct Element {
    int value;
    int id; // Unique ID to track pairs safely even with duplicate values
};

struct ComparisonCounter {
    int count;

    ComparisonCounter() : count(0) {}

    bool lessThan(const Element& a, const Element& b) {
        count++;
        return a.value < b.value;
    }
};

// 1. Jacobsthal Sequence: 1, 3, 5, 11, 21, 43...
std::vector<int> jacobsthalOrder(int m) {
    if (m == 0) return std::vector<int>();
    std::vector<int> jacob;
    jacob.push_back(1);
    jacob.push_back(3);

    while (jacob.back() < m) {
        int next = jacob.back() + 2 * jacob[jacob.size() - 2];
        jacob.push_back(next);
    }

    std::vector<int> order;
    order.push_back(1);
    int prev = 1;

    for (size_t i = 1; i < jacob.size(); ++i) {
        int end = std::min(jacob[i], m);
        for (int idx = end; idx > prev; --idx) {
            order.push_back(idx);
        }
        prev = end;
        if (end == m) break;
    }
    return order;
}

// 2. Odd Numbers Sequence: 1, 3, 5, 7, 9, 11...
std::vector<int> oddOrder(int m) {
    if (m == 0) return std::vector<int>();
    std::vector<int> order;
    order.push_back(1);
    int prev = 1;
    int curr = 3;

    while (prev < m) {
        int end = std::min(curr, m);
        for (int idx = end; idx > prev; --idx) {
            order.push_back(idx);
        }
        prev = end;
        curr += 2;
    }
    return order;
}

// 3. Linear Order: 1, 2, 3, 4, 5...
std::vector<int> linearOrder(int m) {
    std::vector<int> order(m);
    for (int i = 0; i < m; ++i) {
        order[i] = i + 1;
    }
    return order;
}

typedef std::vector<int> (*OrderFn)(int);

std::vector<Element> fordJohnsonSort(const std::vector<Element>& arr, OrderFn orderFn, ComparisonCounter& counter) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) return arr;

    // Step 1: Pair elements into (larger, smaller)
    std::vector<std::pair<Element, Element> > pairs;
    bool hasStraggler = (n % 2 == 1);
    Element straggler;
    straggler.value = 0;
    straggler.id = -1;

    if (hasStraggler) {
        straggler = arr.back();
    }

    for (int i = 0; i + 1 < n; i += 2) {
        if (counter.lessThan(arr[i], arr[i + 1])) {
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
        } else {
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        }
    }

    // Step 2: Recursively sort the larger elements (a_1, a_2, ...)
    std::vector<Element> largerElements;
    largerElements.reserve(pairs.size());
    for (size_t i = 0; i < pairs.size(); ++i) {
        largerElements.push_back(pairs[i].first);
    }

    std::vector<Element> sortedA = fordJohnsonSort(largerElements, orderFn, counter);

    // Reorder pendingB so each b_i aligns with its sorted partner a_i
    std::vector<Element> mainChain = sortedA;
    std::vector<Element> pendingB;
    pendingB.reserve(pairs.size() + (hasStraggler ? 1 : 0));

    for (size_t i = 0; i < sortedA.size(); ++i) {
        for (size_t j = 0; j < pairs.size(); ++j) {
            if (pairs[j].first.id == sortedA[i].id) {
                pendingB.push_back(pairs[j].second);
                break;
            }
        }
    }
    if (hasStraggler) {
        pendingB.push_back(straggler);
    }

    // Step 3: Insert pendingB elements into mainChain using the chosen sequence
    std::vector<int> insertionIndices = orderFn(static_cast<int>(pendingB.size()));

    for (size_t k = 0; k < insertionIndices.size(); ++k) {
        int bIdx = insertionIndices[k];
        Element valToInsert = pendingB[bIdx - 1];

        if (bIdx == 1) {
            // b_1 is guaranteed < a_1 (which is currently at index 0) -> 0 comparisons
            mainChain.insert(mainChain.begin(), valToInsert);
            continue;
        }

        // Find the current index of partner a_i to cap the binary search window
        int high = static_cast<int>(mainChain.size());
        if (bIdx <= static_cast<int>(sortedA.size())) {
            int partnerId = sortedA[bIdx - 1].id;
            for (int i = 0; i < static_cast<int>(mainChain.size()); ++i) {
                if (mainChain[i].id == partnerId) {
                    high = i; // Search strictly to the left of partner a_i
                    break;
                }
            }
        }

        // Binary search in [0, high)
        int low = 0;
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (counter.lessThan(valToInsert, mainChain[mid])) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        mainChain.insert(mainChain.begin() + low, valToInsert);
    }

    return mainChain;
}

bool verifySorted(const std::vector<Element>& v) {
    for (size_t i = 1; i < v.size(); ++i) {
        if (v[i].value < v[i - 1].value) return false;
    }
    return true;
}

struct TestCase {
    std::string name;
    OrderFn fn;
};

int main() {
    // Change SIZE to 10, 22, 44, or 100 
	   const int SIZE = 3000;

    std::srand(42);
    std::vector<Element> testData;
    for (int i = 0; i < SIZE; ++i) {
        Element el;
        el.value = (std::rand() % 1000) + 1;
        el.id = i;
        testData.push_back(el);
    }

    std::vector<TestCase> tests;
    TestCase t1 = {"Jacobsthal (1, 3, 5, 11, 21...)", &jacobsthalOrder};
    TestCase t2 = {"Odd Numbers (1, 3, 5, 7, 9...)", &oddOrder};
    TestCase t3 = {"Linear Order (1, 2, 3, 4, 5...)", &linearOrder};
    tests.push_back(t1);
    tests.push_back(t2);
    tests.push_back(t3);

    for (size_t i = 0; i < tests.size(); ++i) {
        ComparisonCounter counter;
        std::vector<Element> result = fordJohnsonSort(testData, tests[i].fn, counter);

        assert(verifySorted(result));

        std::cout << std::left << std::setw(34) << tests[i].name
                  << " -> " << counter.count << " comparisons\n";
    }

    return 0;
}