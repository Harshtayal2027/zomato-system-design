#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

enum class OrderStatus {
    CREATED,
    CONFIRMED,
    PREPARING,
    PICKED_UP,
    DELIVERED,
    CANCELLED
};

class Order {
private:
    int id;
    int userId;
    int restaurantId;
    vector<int> menuItemIds;
    OrderStatus status;

public:
    Order() {}

    Order(int id, int userId, int restaurantId,
          vector<int> menuItemIds)
        : id(id), userId(userId),
          restaurantId(restaurantId),
          menuItemIds(menuItemIds),
          status(OrderStatus::CREATED) {}

    void updateStatus(OrderStatus newStatus) {
        status = newStatus;
    }

    int getId() const { return id; }

    OrderStatus getStatus() const { return status; }
};

class IOrderRepository {
public:
    virtual void save(Order order) = 0;
    virtual Order getById(int id) = 0;
};

class OrderRepository : public IOrderRepository {
private:
    unordered_map<int, Order> orders;

public:
    void save(Order order) override {
        orders[order.getId()] = order;
    }

    Order getById(int id) override {
        return orders[id];
    }
};

class OrderService {
private:
    IOrderRepository* orderRepo;

public:
    OrderService(IOrderRepository* repo) {
        orderRepo = repo;
    }

    Order createOrder(int orderId,
                      int userId,
                      int restaurantId,
                      vector<int> items) {

        Order order(orderId, userId, restaurantId, items);
        orderRepo->save(order);

        cout << "Order Created\n";
        return order;
    }

    void updateOrderStatus(int orderId, OrderStatus status) {
        Order order = orderRepo->getById(orderId);
        order.updateStatus(status);
        orderRepo->save(order);

        cout << "Order Status Updated\n";
    }
};

class IPaymentStrategy {
public:
    virtual bool pay(double amount) = 0;
};

class CardPayment : public IPaymentStrategy {
public:
    bool pay(double amount) override {
        cout << "Paid using Card: " << amount << endl;
        return true;
    }
};

class UPIPayment : public IPaymentStrategy {
public:
    bool pay(double amount) override {
        cout << "Paid using UPI: " << amount << endl;
        return true;
    }
};

class PaymentService {
private:
    IPaymentStrategy* paymentStrategy;

public:
    void setStrategy(IPaymentStrategy* strategy) {
        paymentStrategy = strategy;
    }

    bool processPayment(double amount) {
        return paymentStrategy->pay(amount);
    }
};

class DeliveryPartner {
public:
    int id;
    string name;
    bool available;

    DeliveryPartner(int id, string name)
        : id(id), name(name), available(true) {}
};

class DeliveryService {
private:
    vector<DeliveryPartner> partners;

public:
    void addPartner(DeliveryPartner p) {
        partners.push_back(p);
    }

    DeliveryPartner* assignPartner() {

        for (auto &p : partners) {
            if (p.available) {
                p.available = false;
                return &p;
            }
        }

        return nullptr;
    }
};

class INotificationObserver {
public:
    virtual void notify(string message) = 0;
};

class SMSNotification : public INotificationObserver {
public:
    void notify(string message) override {
        cout << "SMS: " << message << endl;
    }
};

class EmailNotification : public INotificationObserver {
public:
    void notify(string message) override {
        cout << "Email: " << message << endl;
    }
};

class NotificationService {
private:
    vector<INotificationObserver*> observers;

public:
    void addObserver(INotificationObserver* obs) {
        observers.push_back(obs);
    }

    void notifyAll(string message) {
        for (auto obs : observers)
            obs->notify(message);
    }
};



int main() {

   
    OrderRepository orderRepo;
    OrderService orderService(&orderRepo);

    // Create Order 

    vector<int> items = {101, 102, 103};

    Order order = orderService.createOrder(
        1,     
        1001,  
        2001,  
        items
    );

    // Payment 

    PaymentService paymentService;

    UPIPayment upi;
    paymentService.setStrategy(&upi);
    paymentService.processPayment(450);

    // Delivery Matching 

    DeliveryService deliveryService;

    deliveryService.addPartner(
        DeliveryPartner(1, "Ravi")
    );

    DeliveryPartner* partner =
        deliveryService.assignPartner();

    if (partner)
        cout << "Assigned Delivery Partner: "
             << partner->name << endl;

    // Notification 

    NotificationService notifyService;

    SMSNotification sms;
    EmailNotification email;

    notifyService.addObserver(&sms);
    notifyService.addObserver(&email);

    notifyService.notifyAll("Order Placed Successfully");

    //Update Order 

    orderService.updateOrderStatus(
        1,
        OrderStatus::DELIVERED
    );

    return 0;
}