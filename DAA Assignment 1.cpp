#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <sstream>

using namespace std;

struct Purchase {
    string id;
    time_t created_at;
};

// Function to create random purchase data
void create_random_purchases(vector<Purchase> &records, int count) {
    tm start_time = {};
    start_time.tm_year = 2025 - 1900;
    start_time.tm_mon = 5;   // June
    start_time.tm_mday = 24;
    start_time.tm_hour = 12;

    time_t base_time = mktime(&start_time);

    for (int i = 0; i < count; i++) {
        int offset_minutes = rand() % 100000; // ~70 days
        time_t random_time = base_time + (offset_minutes * 60);

        records.push_back({ "PUR" + to_string(i + 1), random_time });
    }
}

// Merge function for sorting
void combine(vector<Purchase> &records, int left, int mid, int right) {
    int left_size = mid - left + 1;
    int right_size = right - mid;

    vector<Purchase> left_part(records.begin() + left, records.begin() + mid + 1);
    vector<Purchase> right_part(records.begin() + mid + 1, records.begin() + right + 1);

    int i = 0, j = 0, k = left;

    while (i < left_size && j < right_size) {
        if (left_part[i].created_at <= right_part[j].created_at)
            records[k++] = left_part[i++];
        else
            records[k++] = right_part[j++];
    }

    while (i < left_size)
        records[k++] = left_part[i++];

    while (j < right_size)
        records[k++] = right_part[j++];
}

// Recursive merge sort
void sort_purchases(vector<Purchase> &records, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        sort_purchases(records, left, mid);
        sort_purchases(records, mid + 1, right);
        combine(records, left, mid, right);
    }
}

// Print the first n records
void show_top_purchases(const vector<Purchase> &records, int n) {
    for (int i = 0; i < n && i < (int)records.size(); i++) {
        tm *time_info = gmtime(&records[i].created_at);
        char formatted[30];
        strftime(formatted, sizeof(formatted), "%Y-%m-%dT%H:%M:%SZ", time_info);
        cout << "Purchase ID: " << records[i].id << ", Created At: " << formatted << '\n';
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    const int TOTAL_PURCHASES = 1000000;
    vector<Purchase> records;
    records.reserve(TOTAL_PURCHASES);

    create_random_purchases(records, TOTAL_PURCHASES);
    sort_purchases(records, 0, TOTAL_PURCHASES - 1);

    show_top_purchases(records, 10);

    return 0;
}

