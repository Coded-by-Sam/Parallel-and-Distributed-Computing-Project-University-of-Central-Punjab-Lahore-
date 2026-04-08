
#include <iostream>
#include <vector>
#include <pthread.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

struct Auction {
    float current_bid;
    int total_bids;
    float bid_increment;
};

vector<Auction> auctions(1000, {500.0, 10, 20.0});
vector<float> new_bids(1000, 550.0);
vector<bool> results(1000, false);
const int NUM_THREADS = 4;
pthread_mutex_t mutex;

bool validate_bid(float bidAmount, float currentBid, float increment) {
    return bidAmount >= (currentBid + increment);
}

void* process_bids(void* arg) {
    int tid = *(int*)arg;
    int chunk = auctions.size() / NUM_THREADS;
    int start = tid * chunk;
    int end = (tid == NUM_THREADS - 1) ? auctions.size() : start + chunk;

    for (int i = start; i < end; ++i) {
        if (validate_bid(new_bids[i], auctions[i].current_bid, auctions[i].bid_increment)) {
            pthread_mutex_lock(&mutex);
            auctions[i].current_bid = new_bids[i];
            auctions[i].total_bids++;
            results[i] = true;
            pthread_mutex_unlock(&mutex);
        }
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    auto start = high_resolution_clock::now();
    for (int i = 0; i < NUM_THREADS; ++i) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, process_bids, (void*)&ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;
    cout << "Pthreads Execution Time: " << elapsed.count() << "s" << endl;

    pthread_mutex_destroy(&mutex);
    return 0;
}
