
#include <iostream>
#include <vector>
#include <string>
#include <pthread.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

struct Product {
    string title;
    string category;
    float price;
    float popularity;
};

vector<Product> products(5000, {"iPhone 15", "electronics", 799.0, 0.8});
vector<float> scores(5000, 0.0);
string query = "iPhone";
const int NUM_THREADS = 4;

float compute_score(const Product& product) {
    float score = 0;
    if (product.title.find(query) != string::npos) score += 1.0;
    if (product.category == "electronics") score += 0.5;
    score += product.popularity * 0.2;
    return score;
}

void* score_thread(void* arg) {
    int tid = *(int*)arg;
    int chunk = products.size() / NUM_THREADS;
    int start = tid * chunk;
    int end = (tid == NUM_THREADS - 1) ? products.size() : start + chunk;

    for (int i = start; i < end; ++i) {
        scores[i] = compute_score(products[i]);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    auto start = high_resolution_clock::now();
    for (int i = 0; i < NUM_THREADS; ++i) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, score_thread, (void*)&ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;
    cout << "Pthreads Execution Time: " << elapsed.count() << "s" << endl;
    return 0;
}
