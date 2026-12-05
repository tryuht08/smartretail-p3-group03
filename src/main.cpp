#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Product {
    string id, name, category, brand;
    long long price;
    int ratingTenths;
};

struct Recommendation {
    Product product;
    int score;
    vector<string> reasons;
};
bool comesBefore(const Recommendation& a, const Recommendation& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }

    if (a.product.ratingTenths != b.product.ratingTenths) {
        return a.product.ratingTenths > b.product.ratingTenths;
    }

    if (a.product.price != b.product.price) {
        return a.product.price < b.product.price;
    }

    return a.product.id < b.product.id;
}

void sortRecommendations(vector<Recommendation>& recommendations) {
    int n = static_cast<int>(recommendations.size());

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (comesBefore(recommendations[j + 1], recommendations[j])) {
                Recommendation temp = recommendations[j];
                recommendations[j] = recommendations[j + 1];
                recommendations[j + 1] = temp;
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

vector<Recommendation> topK(const vector<Recommendation>& recommendations,
                            int k = 3) {
    vector<Recommendation> result;

    if (k <= 0) {
        return result;
    }

    vector<Recommendation> sorted = recommendations;
    sortRecommendations(sorted);

    int count = k;
    if (count > static_cast<int>(sorted.size())) {
        count = static_cast<int>(sorted.size());
    }

    for (int i = 0; i < count; i++) {
        result.push_back(sorted[i]);
    }

    return result;
}

int main() {
    vector<Recommendation> recommendations; 

    sortRecommendations(recommendations);
    vector<Recommendation> best = topK(recommendations);
    vector<Recommendation> none = topK(recommendations, 0);

    cout << "T09 program runs successfully.\n";
    cout << "Recommendations available: " << recommendations.size() << '\n';
    cout << "Top 3 count: " << best.size() << '\n';
    cout << "Top 0 count: " << none.size() << '\n';
    cout << "Real ranking test: not available until scored recommendations exist.\n";

    return 0;
}
