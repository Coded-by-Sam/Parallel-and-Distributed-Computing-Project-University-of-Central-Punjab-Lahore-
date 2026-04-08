
#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

struct Auction {
    float current_bid;
    int total_bids;
    float bid_increment;
};

int main() {
    vector<Auction> auctions(1000, {500.0, 10, 20.0});
    vector<float> new_bids(1000, 550.0);
    vector<bool> results(1000, false);

    auto start = high_resolution_clock::now();
    #pragma omp parallel for
    for (int i = 0; i < auctions.size(); ++i) {
        if (new_bids[i] >= auctions[i].current_bid + auctions[i].bid_increment) {
            #pragma omp critical
            {
                auctions[i].current_bid = new_bids[i];
                auctions[i].total_bids++;
                results[i] = true;
            }
        }
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;
    cout << "OpenMP Execution Time: " << elapsed.count() << "s" << endl;
    return 0;
}
