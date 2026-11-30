
class Cashier {
public:
    int n;                  // Apply discount after every n customers
    int discount;           // Discount percentage
    int customerNumber = 0; // Tracks the number of customers served

    // Stores product ID -> product price
    unordered_map<int, int> ump;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {

        this->n = n;
        this->discount = discount;

        // Store each product ID with its corresponding price.
        // products[i] represents the product ID.
        // prices[i] represents the price of that product.
        for(int i = 0; i < products.size(); i++)
        {
            int id = products[i];
            int price = prices[i];

            ump[id] = price;
        }
    }

    double getBill(vector<int> product, vector<int> amount) {

        // Increment the customer counter whenever a customer places an order.
        customerNumber++;

        // Stores the total bill before applying any discount.
        double bill = 0;

        // Calculate the total bill for the current customer.
        for(int i = 0; i < product.size(); i++)
        {
            int id = product[i];       // Current product ID
            int count = amount[i];     // Quantity of this product

            // Get the product price from the map.
            // Multiply price by quantity and add it to the bill.
            bill += ump[id] * count;
        }

        // Check whether the current customer is the nth customer.
        if(customerNumber == n)
        {
            // Reset the counter because the discount cycle is complete.
            customerNumber = 0;

            // Apply the discount percentage.
            // Example: 20% discount means customer pays 80% of the bill.
            bill = bill * ((100 - discount) / 100.0);
        }

        // Return the final bill.
        return bill;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Apply Discount Every N Orders (LC 1357)      │
├──────────────────────────────────────────────┤
│ Approach: HashMap + Counter                  │
│                                              │
│ Key Idea:                                    │
│ Store product prices in a HashMap and apply  │
│ discount to every nth customer.              │
│                                              │
│ 1. Store product ID -> price in HashMap.     │
│ 2. Increment customer counter on each order. │
│ 3. Calculate bill using price * quantity.    │
│ 4. If counter == n, apply discount.          │
│ 5. Reset counter to zero.                    │
│                                              │
│ Constructor Time: O(P)                       │
│ getBill Time:    O(K) average                │
│ Space:           O(P)                        │
└──────────────────────────────────────────────┘

*/
