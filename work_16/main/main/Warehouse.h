#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Product { std::string name; int stock = 0; };

class Movement {
protected:
    int amount;
public:
    std::string sku;
    Movement(std::string sku, int amount);
    virtual ~Movement() = default;
    int quantity() const { return amount; }
    virtual int stockAfter(int before) const = 0;
    virtual char type() const = 0;
    static std::unique_ptr<Movement> create(char type, const std::string& sku, int amount);
};

class Receipt : public Movement {
public:
    using Movement::Movement;
    int stockAfter(int before) const override;
    char type() const override { return 'R'; }
};

class Shipment : public Movement {
public:
    using Movement::Movement;
    int stockAfter(int before) const override;
    char type() const override { return 'S'; }
};

class Warehouse {
    std::map<std::string, Product> goods;
    std::vector<std::unique_ptr<Movement>> history;
public:
    void add(const std::string& sku, const std::string& name);
    void post(char type, const std::string& sku, int amount);
    void printStock() const;
    void printHistory() const;
    void save(const std::string& file) const;
    void load(const std::string& file);
};
