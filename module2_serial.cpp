
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
using namespace std;
using namespace std::chrono;

struct Product {
    string title;
    string category;
    float price;
    float popularity;
};

float compute_score(const Product& product, const string& query) {
    float score = 0;
    if (product.title.find(query) != string::npos) score += 1.0;
    if (product.category == "electronics") score += 0.5;
    score += product.popularity * 0.2;
    return score;
}

int main() {
    vector<Product> products(5000, {"iPhone 15", "electronics", 799.0, 0.8});
    vector<float> scores(products.size(), 0.0);
    string query = "iPhone";

    auto start = high_resolution_clock::now();
    for (int i = 0; i < products.size(); ++i) {
        scores[i] = compute_score(products[i], query);
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;
    cout << "Serial Execution Time: " << elapsed.count() << "s" << endl;
    return 0;
}
