
#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

struct Auction {
    int id;
    float current_bid;
    int total_bids;
    float bid_increment;
};

bool validate_bid(float bidAmount, float currentBid, float increment) {
    return bidAmount >= (currentBid + increment);
}

int main() {
    vector<Auction> auctions(1000, {0, 500.0, 10, 20.0});
    vector<float> new_bids(1000, 550.0);
    vector<bool> results(1000, false);

    auto start = high_resolution_clock::now();
    for (int i = 0; i < auctions.size(); ++i) {
        if (validate_bid(new_bids[i], auctions[i].current_bid, auctions[i].bid_increment)) {
            auctions[i].current_bid = new_bids[i];
            auctions[i].total_bids++;
            results[i] = true;
        }
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;
    cout << "Serial Execution Time: " << elapsed.count() << "s" << endl;
    return 0;
}
