#include <iostream>
#include <vector>
#include <string>

using namespace std;

template <typename T>
class InventoryLists
{
private:
    vector<T> products;

public:
    void addProduct(const T &item)
    {
        products.push_back(item);
        cout << "Product added successfully." << endl;
    }

    void removeProduct(int productId)
    {
        if (productId < 1 || productId > products.size())
        {
            cerr << "Invalid product ID." << endl;
            return;
        }
        products.erase(products.begin() + productId - 1);
    }

    int getProductCount() const
    {
        return products.size();
    }

    vector<T> getProducts() const
    {
        return products;
    }

    void displayProducts() const
    {
        cout << "===== Products in Inventory =====" << endl;
        int i = 1;
        for (const auto &product : products)
        {
            cout << i++ << ". " << product.getName() << endl;
        }
    }
};

// Function to format number as VND currency
string formatVND(double amount)
{
    long long n = static_cast<long long>(abs(amount));
    string s = to_string(n);
    int insertPosition = s.length() - 3;
    while (insertPosition > 0)
    {
        s.insert(insertPosition, ".");
        insertPosition -= 3;
    }
    return s + " VND";
}

class IDiscountable
{
public:
    virtual double applyDiscount(double rate) = 0;
    virtual ~IDiscountable() = default;
};

class Product : public IDiscountable
{
protected:
    static int nextId;
    int id;
    string name;
    double price;
    int stock;

public:
    Product(const string &name, double price, int stock)
        : id(nextId++), name(name), price(price), stock(stock) {}

    virtual ~Product() = default;

    virtual void displayInfo() const
    {
        cout << "Product ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Price: " << formatVND(price) << endl;
        cout << "Stock: " << stock << endl;
    }

    virtual void updateStock(int quantity)
    {
        stock += quantity;
        cout << "Stock updated. New stock: " << stock << endl;
    }

    virtual double applyDiscount(double rate) override
    {
        if (rate < 0 || rate > 100)
        {
            cerr << "Invalid discount rate." << endl;
            return price;
        }
        price -= price * rate / 100;
        return price;
    }

    bool operator==(const Product &other) const
    {
        return (this->name == other.name) && (this->price == other.price);
    }

    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }
};

int Product::nextId = 1;

class Electronics : public Product
{
private:
    string brand;
    int warrantyMonths;

public:
    Electronics(const string &name, double price, int stock,
                const string &brand, int warrantyMonths)
        : Product(name, price, stock), brand(brand), warrantyMonths(warrantyMonths) {}

    virtual void displayInfo() const override
    {
        Product::displayInfo();
        cout << "Brand: " << brand << endl;
        cout << "Warranty: " << warrantyMonths << " months" << endl;
    }

    virtual void updateStock(int quantity) override
    {
        stock += quantity;
        cout << "Electronics stock updated with handling fee applied." << endl;
        cout << "New stock: " << stock << endl;
    }

    virtual double applyDiscount(double discountRate) override
    {
        if (discountRate > 15)
        {
            discountRate = 15;
            cout << "Maximum discount for electronics is 15%" << endl;
        }
        return Product::applyDiscount(discountRate);
    }
};

class ShoppingCart : public IDiscountable
{
private:
    InventoryLists<Product> cartItems;
    double totalPrice = 0.0;

public:
    ShoppingCart() : totalPrice(0.0) {}

    // operator to add product to cart
    ShoppingCart operator+=(const Product &product)
    {
        cartItems.addProduct(product);
        totalPrice += product.getPrice();
        return *this;
    }

    virtual double applyDiscount(double discountRate) override
    {
        double discountPrice = totalPrice * discountRate / 100;
        totalPrice -= discountPrice;
        cout << "Cart discount applied! Discount amount: " << formatVND(discountPrice) << endl;
        cout << "New total: " << formatVND(totalPrice) << endl;
        return totalPrice;
    }

    void displayCart() const
    {
        cout << "===== Shopping Cart =====" << endl;
        const auto &items = cartItems.getProducts();
        for (int i = 0; i < items.size(); i++)
        {
            cout << i + 1 << ". " << items[i].getName() << " - " << formatVND(items[i].getPrice()) << endl;
        }
        cout << "Total Price: " << formatVND(totalPrice) << endl;
        cout << "Total Items: " << items.size() << endl;
    }

    double getTotalPrice() const { return totalPrice; }
    int getItemCount() const { return cartItems.getProductCount(); }
};

class Order
{
private:
    static int nextOrderId;
    int orderId;
    ShoppingCart cart;
    string customerName;
    string status; // Pending, Shipped, Delivered, Cancelled

public:
    Order(const ShoppingCart &cart, const string &customerName)
        : orderId(nextOrderId++), cart(cart), customerName(customerName), status("Pending") {}

    void displayOrderDetails() const
    {
        cout << "===== Order Details =====" << endl;
        cout << "Order ID: " << orderId << endl;
        cout << "Customer: " << customerName << endl;
        cout << "Status: " << status << endl;
        cart.displayCart();
    }

    void updateStatus(const string &newStatus)
    {
        status = newStatus;
        cout << "Order status updated to: " << status << endl;
    }

    int getOrderId() const { return orderId; }
    string getStatus() const { return status; }
};

int Order::nextOrderId = 10000;

int main()
{
    cout << "===== ECOMMERCE PRODUCT MANAGEMENT SYSTEM =====\n\n";

    // Create regular products
    Product jeans("Jeans", 450000, 10);
    jeans.displayInfo();
    Product helmet("Helmet", 850000, 25);
    helmet.displayInfo();
    Product chair("Gaming Chair", 2500000, 15);
    chair.displayInfo();

    // Create electronics products
    Electronics smartphone("iPhone 15", 25000000, 20, "Apple", 12);
    smartphone.displayInfo();
    Electronics tablet("iPad Air", 18000000, 12, "Apple", 12);
    tablet.displayInfo();
    cout << endl;

    // Create inventory and add products
    cout << "Testing Inventory Management" << endl;
    InventoryLists<Product> inventory;
    InventoryLists<Electronics> electronicsInventory;
    // Add products to inventory
    inventory.addProduct(jeans);
    inventory.addProduct(helmet);
    inventory.addProduct(chair);

    electronicsInventory.addProduct(smartphone);
    electronicsInventory.addProduct(tablet);

    cout << "\nCurrent inventory:" << endl;
    inventory.displayProducts();
    cout << "\nElectronics inventory:" << endl;
    electronicsInventory.displayProducts();
    cout << "Total products in main inventory: " << inventory.getProductCount() << endl;
    cout << endl;

    // Update stock
    cout << "Testing Stock Updates" << endl;
    cout << "\nUpdating helmet stock (+5):" << endl;
    helmet.updateStock(5);
    cout << "\nUpdating smartphone stock (+3):" << endl;
    smartphone.updateStock(3);
    cout << endl;

    // Apply discounts
    cout << "Testing Discount Application" << endl;
    cout << "\nOriginal jeans price: " << formatVND(jeans.getPrice()) << endl;
    double newJeansPrice = jeans.applyDiscount(10); // 10% discount
    cout << "After 10% discount: " << endl;
    jeans.displayInfo();
    cout << endl;

    cout << "\nOriginal smartphone price: " << formatVND(smartphone.getPrice()) << endl;
    double newSmartphonePrice = smartphone.applyDiscount(20); // 20% discount (should be capped at 15%)
    cout << "After attempting 20% discount: " << endl;
    smartphone.displayInfo();   
    cout << endl;

    // Shopping Cart operations
    cout << "Testing Shopping Cart" << endl;
    ShoppingCart cart;

    // Add products to cart using operator
    cart += jeans;
    cart += chair;
    cart += smartphone;

    cout << "\nCart after adding products:" << endl;
    cart.displayCart();

    // Apply discount to cart
    cout << "\nApplying 5% discount to entire cart:" << endl;
    cart.applyDiscount(5);
    cout << endl;

    // Order management
    cout << "Testing Order Management" << endl;
    Order order1(cart, "Nguyen Van A");

    cout << "\nNew order created:" << endl;
    order1.displayOrderDetails();

    cout << "\nUpdating order status:" << endl;
    order1.updateStatus("Shipped");
    order1.updateStatus("Delivered");
    cout << endl;

    // Compare products
    cout << "Testing Product Comparison" << endl;
    jeans.displayInfo();
    
    cout << "Create another Jeans product" << endl;
    Product anotherJeans("Jeans", 405000, 10);
    anotherJeans.displayInfo();
    if (jeans == anotherJeans)
    {
        cout << "Products are the same." << endl;
    }
    else
    {
        cout << "Products are different." << endl;
    }

    // Test inventory removal
    cout << endl
         << "Testing Product Removal from Inventory" << endl;
    cout << "Quantity of products before removal: " << inventory.getProductCount() << endl;
    inventory.removeProduct(2); // Remove helmet
    cout << "Quantity of products after removing item 2: " << inventory.getProductCount() << endl;
    inventory.displayProducts();
    cout << endl;

    // Test invalid operations
    cout << "Testing Error Handling" << endl;
    cout << "\nTesting invalid discount rate:" << endl;
    Product testProduct("Test Product", 1000000, 5);
    testProduct.applyDiscount(-20); // Invalid negative discount
    testProduct.applyDiscount(101); // Invalid discount > 100%

    cout << "\nTesting invalid product removal:" << endl;
    inventory.removeProduct(999); // Invalid product ID

    return 0;
}
