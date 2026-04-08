
#include <iostream>
#include <vector>
#include <string>
#include <omp.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

struct Product {
    string title;
    string category;
    float price;
    float popularity;
};

int main() {
    vector<Product> products(5000, {"iPhone 15", "electronics", 799.0, 0.8});
    vector<float> scores(products.size(), 0.0);
    string query = "iPhone";

    auto start = high_resolution_clock::now();
    #pragma omp parallel for
    for (int i = 0; i < products.size(); ++i) {
        float score = 0;
        if (products[i].title.find(query) != string::npos) score += 1.0;
        if (products[i].category == "electronics") score += 0.5;
        score += products[i].popularity * 0.2;
        scores[i] = score;
    }
    auto end = high_resolution_clock::now();
    duration<double> elapsed = end - start;
    cout << "OpenMP Execution Time: " << elapsed.count() << "s" << endl;
    return 0;
}
