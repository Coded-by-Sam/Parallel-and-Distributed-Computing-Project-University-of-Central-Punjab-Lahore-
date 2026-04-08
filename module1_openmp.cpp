
#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

const int NUM_USERS = 1000;
const int NUM_ITEMS = 500;

int main() {
    vector<vector<float>> user_item_matrix(NUM_USERS, vector<float>(NUM_ITEMS, 1.0));
    vector<float> recommendation_scores(NUM_ITEMS, 0.0);

    auto start = high_resolution_clock::now();
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < NUM_USERS; ++i) {
        for (int j = 0; j < NUM_ITEMS; ++j) {
            #pragma omp atomic
            recommendation_scores[j] += user_item_matrix[i][j];
        }
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;

    cout << "OpenMP Execution Time: " << elapsed.count() << "s" << endl;
    return 0;
}
