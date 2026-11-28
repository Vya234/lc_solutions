class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        long long min_price = 2e9;
        int max_f = 0;
        
        for (const auto& item : items) {
            min_price = min(min_price, (long long)item[1]);
            max_f = max(max_f, item[0]);
        }
        
        vector<int> freq(max_f + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }
        
        vector<int> multiples(max_f + 1, 0);
        for (int i = 1; i <= max_f; i++) {
            if (!freq[i]) continue;
            for (int j = i; j <= max_f; j += i) {
                multiples[i] += freq[j];
            }
        }
        
        map<long long, long long> offers;
        for (const auto& item : items) {
            long long price = item[1];
            long long limit = multiples[item[0]] - 1;
            
            if (limit > 0 && price < 2 * min_price) {
                offers[price] += limit;
            }
        }
        
        long long total_items = 0;
        long long curr_budget = budget;
        
        for (auto const& [price, limit] : offers) {
            long long take = min(limit, curr_budget / price);
            total_items += take * 2;
            curr_budget -= take * price;
        }
        
        total_items += (curr_budget / min_price);
        
        return total_items;
    }
};