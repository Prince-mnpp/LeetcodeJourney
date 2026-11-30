class Cashier {
public:
    int n;
    double discount;
    vector<int> products;
    vector<int> prices;
    int num;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this -> discount = discount;
        this -> n = n;
        this -> products = products;
        this -> prices = prices;
        num = n;
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        num--;
        double total = 0;

        for(int i=0; i<product.size(); i++){
            int p = product[i];
            int idx;
            for(int j=0; j<products.size(); j++){
                if(p == products[j]){
                    idx = j;
                    break;
                }
            }
            total += prices[idx] * amount[i];
        }
        if(num == 0){
            num = n;
            return (total * ((100-discount)/100));
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */