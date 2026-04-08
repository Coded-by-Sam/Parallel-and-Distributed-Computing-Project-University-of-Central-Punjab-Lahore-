
#include <iostream>
#include <vector>
#include <pthread.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

const int NUM_USERS = 1000;
const int NUM_ITEMS = 500;
const int NUM_THREADS = 4;

vector<vector<float>> user_item_matrix(NUM_USERS, vector<float>(NUM_ITEMS, 1.0));
vector<float> recommendation_scores(NUM_ITEMS, 0.0);
pthread_mutex_t lock;

void* compute_recommendations(void* arg) {
    int tid = *(int*)arg;
    int chunk = NUM_USERS / NUM_THREADS;
    int start = tid * chunk;
    int end = (tid == NUM_THREADS - 1) ? NUM_USERS : start + chunk;

    for (int i = start; i < end; ++i) {
        for (int j = 0; j < NUM_ITEMS; ++j) {
            pthread_mutex_lock(&lock);
            recommendation_scores[j] += user_item_matrix[i][j];
            pthread_mutex_unlock(&lock);
        }
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);

    auto start = high_resolution_clock::now();
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, compute_recommendations, (void*)&thread_ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;

    cout << "Pthreads Execution Time: " << elapsed.count() << "s" << endl;
    pthread_mutex_destroy(&lock);
    return 0;
}
